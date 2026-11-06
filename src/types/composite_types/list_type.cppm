module;

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

export module data.list_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.composite_type;
import data.storage;
import data.type;

namespace data {

/**
 * @brief List data type: an ordered grouping that may contain duplicate
 *        values, with optional element type and storage (FR-015).
 */
export class ListType final : public CompositeType {
public:
    /**
     * @brief Create a list data type.
     * @param element_type Optional element type.
     * @param storage Optional storage descriptor; requires an element type.
     * @throws std::invalid_argument For storage without an element type (FR-017).
     */
    explicit ListType(std::shared_ptr<const Type> element_type = nullptr,
                      std::optional<Storage> storage = {})
        : CompositeType(TypeId::List, compute_level(element_type, storage)),
          element_(std::move(element_type)),
          storage_(storage) {
        if (storage_.has_value() && element_ == nullptr) {
            throw std::invalid_argument("List storage is specified, but not element type");
        }
    }

    /// Return the optional element type.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    /// Return the optional storage descriptor.
    [[nodiscard]] auto storage() const -> std::optional<Storage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override {
        const auto* provided_list = dynamic_cast<const ListType*>(&provided);
        if (provided_list == nullptr) {
            return kind_mismatch_result(provided, *this);
        }
        if (element_ != nullptr) {
            // Element types are compared recursively with the full rules (FR-016).
            auto element_result = check_element_constraint(*provided_list, provided.describe(),
                                                           "List", *element_, describe(), "List");
            if (!element_result.compatible) {
                return element_result;
            }
        }
        if (storage_.has_value()) {
            if (!provided_list->storage_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required storage is not specified in the provided type");
            }
            if (!(*provided_list->storage_ == *storage_)) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the storage modes or their size or capacity values do not match");
            }
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "List(element type: ";
        text += element_ != nullptr ? element_->describe() : std::string{"None"};
        text += ", storage: ";
        text += storage_.has_value() ? storage_->describe() : std::string{"None"};
        text += ")";
        return text;
    }

    // Access requires storage and an Access-level element type (FR-023).
    [[nodiscard]] static auto compute_level(const std::shared_ptr<const Type>& element_type,
                                            const std::optional<Storage>& storage) -> TypeLevel {
        return storage.has_value() && element_type != nullptr &&
                       element_type->level() == TypeLevel::Access
                   ? TypeLevel::Access
                   : TypeLevel::Compare;
    }

    std::shared_ptr<const Type> element_;
    std::optional<Storage> storage_;
};

/**
 * @brief Create a List type.
 * @param element_type Optional element type.
 * @param storage Optional storage descriptor; requires an element type.
 * @throws std::invalid_argument For storage without an element type (FR-017).
 */
export [[nodiscard]] auto make_list(std::shared_ptr<const Type> element_type = nullptr,
                                    std::optional<Storage> storage = {}) -> Type {
    return Type(std::make_shared<const ListType>(std::move(element_type), storage));
}

/// Predefined unspecified List (FR-018).
export [[nodiscard]] auto list() -> const Type& {
    static const Type predefined = make_list();
    return predefined;
}

}  // namespace data
