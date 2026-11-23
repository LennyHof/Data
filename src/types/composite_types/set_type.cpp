module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

module data.set_type;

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

// Access requires element type and ordering, with an Access-level element (FR-015).
auto compute_level(const std::shared_ptr<const Type>& element_type,
                   const std::optional<Ordering>& ordering) -> TypeLevel {
    return element_type != nullptr && ordering.has_value() &&
                   element_type->level() == TypeLevel::Access
               ? TypeLevel::Access
               : TypeLevel::Compare;
}

// Set values are comparable only when the set is ordered with a specified
// comparable element type (FR-015).
auto compute_values_comparable(const std::shared_ptr<const Type>& element_type,
                               const std::optional<Ordering>& ordering) -> bool {
    return ordering == Ordering::Ordered && element_type != nullptr &&
           element_type->values_comparable();
}

}  // namespace

SetType::SetType(std::shared_ptr<const Type> element_type, std::optional<Ordering> ordering)
    : CompositeType(kTypeId, compute_level(element_type, ordering),
                    compute_values_comparable(element_type, ordering),
                    compute_level(element_type, ordering) == TypeLevel::Access
                        ? std::optional{AccessorId::Set}
                        : std::nullopt),
      element_(std::move(element_type)),
      ordering_(ordering) {
    // Reject an ordered set with a specified non-comparable element type with
    // the exact diagnostic (FR-014).
    if (ordering_ == Ordering::Ordered && element_ != nullptr && !element_->values_comparable()) {
        detail::throw_invalid_definition(detail::substitute(
            detail::kOrderedSetElementNotComparable, type_id_name(element_->id())));
    }
}

// Provided-versus-required rules for Set (FR-014): each specified required
// element type and ordering must be present and satisfied by the provided
// type; element types compare recursively with the full rules.
auto SetType::check_provided(const DataType& provided) const -> CompatibilityResult {
    const auto* provided_set = dynamic_cast<const SetType*>(&provided);
    if (provided_set == nullptr) {
        return kind_mismatch_result(provided, *this);
    }
    if (element_ != nullptr) {
        auto element_result = check_element_constraint(*provided_set, provided.describe(), "Set",
                                                       *element_, describe(), "Set");
        if (!element_result.compatible) {
            return element_result;
        }
    }
    if (ordering_.has_value()) {
        if (!provided_set->ordering_.has_value()) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required ordering is not specified in the provided type");
        }
        if (*provided_set->ordering_ != *ordering_) {
            return detail::incompatible_result(provided.describe(), describe(),
                                               "the orderings do not match");
        }
    }
    return detail::compatible_result();
}

// Description format: Set(element type: ..., ordering: ...) with None markers.
auto SetType::build_description() const -> std::string {
    std::string text = "Set(element type: ";
    text += element_description(*this);
    text += ", ordering: ";
    text += ordering_.has_value() ? ordering_name(*ordering_) : std::string_view{"None"};
    text += ")";
    return text;
}

auto make_set(std::shared_ptr<const Type> element_type, std::optional<Ordering> ordering)
    -> std::shared_ptr<const SetType> {
    return std::make_shared<const SetType>(std::move(element_type), ordering);
}

// Predefined Set forms (FR-016, FR-022). Each accessor returns one shared instance.
auto set() -> std::shared_ptr<const SetType> {
    static const auto predefined = make_set();
    return predefined;
}

auto ordered_set() -> std::shared_ptr<const SetType> {
    static const auto predefined = make_set(nullptr, Ordering::Ordered);
    return predefined;
}

auto unordered_set() -> std::shared_ptr<const SetType> {
    static const auto predefined = make_set(nullptr, Ordering::Unordered);
    return predefined;
}

}  // namespace data
