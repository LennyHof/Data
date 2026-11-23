module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

module data.map_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.ordering;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

namespace {

// Access requires key type, value type, and key ordering, with Access-level
// key and value types (FR-018).
auto compute_level(const std::shared_ptr<const Type>& key_type,
                   const std::shared_ptr<const Type>& value_type,
                   const std::optional<Ordering>& ordering) -> TypeLevel {
    return key_type != nullptr && value_type != nullptr && ordering.has_value() &&
                   key_type->level() == TypeLevel::Access &&
                   value_type->level() == TypeLevel::Access
               ? TypeLevel::Access
               : TypeLevel::Compare;
}

// Map values are comparable only when key and value types are specified and
// both types' values are comparable (FR-018).
auto compute_values_comparable(const std::shared_ptr<const Type>& key_type,
                               const std::shared_ptr<const Type>& value_type) -> bool {
    return key_type != nullptr && value_type != nullptr && key_type->values_comparable() &&
           value_type->values_comparable();
}

}  // namespace

MapType::MapType(std::shared_ptr<const Type> key_type, std::shared_ptr<const Type> value_type,
                 std::optional<Ordering> ordering)
    : CompositeType(kTypeId, compute_level(key_type, value_type, ordering),
                    compute_values_comparable(key_type, value_type),
                    compute_level(key_type, value_type, ordering) == TypeLevel::Access
                        ? std::optional{AccessorId::Map}
                        : std::nullopt),
      key_(std::move(key_type)),
      value_(std::move(value_type)),
      ordering_(ordering) {
    // Reject an ordered map with a specified non-comparable key type with the
    // exact diagnostic (FR-017).
    if (ordering_ == Ordering::Ordered && key_ != nullptr && !key_->values_comparable()) {
        detail::throw_invalid_definition(
            detail::substitute(detail::kOrderedMapKeyNotComparable, type_id_name(key_->id())));
    }
}

// Provided-versus-required rules for Map (FR-017): each specified required
// key type, value type, and key ordering must be present and satisfied by the
// provided type; key and value types compare recursively with the full rules.
auto MapType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_map = dynamic_cast<const MapType*>(&provided);
    if (provided_map == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (key_ != nullptr) {
        if (provided_map->key_ == nullptr) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required key type is not specified in the provided type");
        }
        auto key_result = provided_map->key_->check_compatibility(*key_);
        if (!key_result.compatible) {
            return detail::nested_position_result("key type", "Map", "Map", key_result.details);
        }
    }
    if (value_ != nullptr) {
        if (provided_map->value_ == nullptr) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required value type is not specified in the provided type");
        }
        auto value_result = provided_map->value_->check_compatibility(*value_);
        if (!value_result.compatible) {
            return detail::nested_position_result("value type", "Map", "Map",
                                                  value_result.details);
        }
    }
    if (ordering_.has_value()) {
        if (!provided_map->ordering_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required key ordering is not specified in the provided type");
        }
        if (*provided_map->ordering_ != *ordering_) {
            return detail::incompatible_result(provided.describe(), describe(),
                                               "the key orderings do not match");
        }
    }
    return detail::compatible_result();
}

// Description format: Map(key type: ..., value type: ..., key ordering: ...)
// with None markers; key and value types render as nested full descriptions.
auto MapType::build_description() const -> std::string {
    std::string text = "Map(key type: ";
    text += key_ != nullptr ? key_->describe() : std::string{"None"};
    text += ", value type: ";
    text += value_ != nullptr ? value_->describe() : std::string{"None"};
    text += ", key ordering: ";
    text += ordering_.has_value() ? ordering_name(*ordering_) : std::string_view{"None"};
    text += ")";
    return text;
}

auto make_map(std::shared_ptr<const Type> key_type, std::shared_ptr<const Type> value_type,
              std::optional<Ordering> ordering) -> std::shared_ptr<const MapType> {
    return std::make_shared<const MapType>(
        std::move(key_type), std::move(value_type), ordering);
}

// Predefined Map forms (FR-019, FR-022). Each accessor returns one shared instance.
auto map() -> std::shared_ptr<const MapType> {
    static const auto predefined = make_map();
    return predefined;
}

auto ordered_map() -> std::shared_ptr<const MapType> {
    static const auto predefined = make_map(nullptr, nullptr, Ordering::Ordered);
    return predefined;
}

auto unordered_map() -> std::shared_ptr<const MapType> {
    static const auto predefined = make_map(nullptr, nullptr, Ordering::Unordered);
    return predefined;
}

}  // namespace data
