module;

#include <memory>
#include <optional>
#include <string>
#include <utility>

module data.list_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.storage;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

ListType::ListType(std::shared_ptr<const Type> element_type, std::optional<Storage> storage)
    : CompositeType(
          kTypeId, compute_level(element_type, storage), /*values_comparable=*/true,
          compute_level(element_type, storage) == TypeLevel::Access
              ? std::optional{AccessorId::List}
              : std::nullopt),
      element_(std::move(element_type)),
      storage_(storage) {
    // Reject storage without an element type with the exact diagnostic (FR-017).
    if (storage_.has_value() && element_ == nullptr) {
        detail::throw_invalid_definition(detail::kListStorageWithoutElementType);
    }
}

// Provided-versus-required rules for List (FR-016): every required property
// must be present and compatible; element types compare recursively with the
// full rules; storage compares by exact mode and value.
auto ListType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_list = dynamic_cast<const ListType*>(&provided);
    if (provided_list == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (element_ != nullptr) {
        auto element_result = check_element_constraint(*provided_list, provided.describe(),
                                                       "List", *element_, describe(), "List");
        if (!element_result.compatible) {
            return element_result;
        }
    }
    if (storage_.has_value()) {
        if (!provided_list->storage_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required storage is not specified in the provided type");
        }
        if (!(*provided_list->storage_ == *storage_)) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the storage modes or their size or capacity values do not match");
        }
    }
    return detail::compatible_result();
}

// FR-005 format: List(element type: ..., storage: ...) with None markers.
// The element type renders as the nested type's full description.
auto ListType::build_description() const -> std::string {
    std::string text = "List(element type: ";
    text += element_description(*this);
    text += ", storage: ";
    text += storage_.has_value() ? storage_->describe() : std::string{"None"};
    text += ")";
    return text;
}

// Access requires storage and an Access-level element type (FR-023).
auto ListType::compute_level(const std::shared_ptr<const Type>& element_type,
                             const std::optional<Storage>& storage) -> TypeLevel {
    return storage.has_value() && element_type != nullptr &&
                   element_type->level() == TypeLevel::Access
               ? TypeLevel::Access
               : TypeLevel::Compare;
}

auto make_list(std::shared_ptr<const Type> element_type, std::optional<Storage> storage)
    -> std::shared_ptr<const ListType> {
    return std::make_shared<const ListType>(std::move(element_type), storage);
}

// Predefined unspecified List (FR-018).
auto list() -> std::shared_ptr<const ListType> {
    static const auto predefined = make_list();
    return predefined;
}

}  // namespace data
