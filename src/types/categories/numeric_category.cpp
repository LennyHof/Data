module;

#include <memory>
#include <span>
#include <string>

module data.numeric_category;

import data.type_id;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;
import data.detail;

namespace data {

auto NumericCategory::members() const -> std::span<const TypeId> { return kMembers; }

// A required Numeric accepts a provided Integer, Float, or Decimal (FR-020).
auto NumericCategory::check_provided_data_type(const DataType& provided) const
    -> CompatibilityResult {
    if (!includes(provided.id())) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required category does not include the provided type kind");
    }
    return detail::compatible_result();
}

// Category versus category requires member-set inclusion (FR-027).
auto NumericCategory::check_provided_category(const DataTypeCategory& provided) const
    -> CompatibilityResult {
    if (!includes_all(provided)) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided category is not included in the required category");
    }
    return detail::compatible_result();
}

// Numeric has no properties and renders as its type ID name alone (FR-005).
auto NumericCategory::build_description() const -> std::string { return "Numeric"; }

auto make_numeric() -> std::shared_ptr<const Type> {
    return std::make_shared<const Type>(std::make_unique<const NumericCategory>());
}

// Predefined unspecified Numeric category (FR-024).
auto numeric() -> std::shared_ptr<const Type> {
    static const auto predefined = make_numeric();
    return predefined;
}

}  // namespace data
