module;

#include <memory>
#include <string>

module data.boolean_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

// Boolean has no properties, so it is always Access-level and its values are
// comparable (FR-006, FR-004).
BooleanType::BooleanType()
    : PrimitiveType(kTypeId, TypeLevel::Access, true, AccessorId::Boolean) {}

// Any provided Boolean satisfies any required Boolean (FR-006).
auto BooleanType::check_provided(const DataType& provided) const -> CompatibilityResult {
    if (provided.id() != kTypeId) {
        return kind_mismatch_result(provided, *this);
    }
    return detail::compatible_result();
}

// Boolean has no properties and renders as its type ID name alone.
auto BooleanType::build_description() const -> std::string { return "Boolean"; }

auto make_boolean() -> std::shared_ptr<const BooleanType> {
    return std::make_shared<const BooleanType>();
}

// Predefined unconstrained Boolean (FR-006, FR-022).
auto boolean() -> std::shared_ptr<const BooleanType> {
    static const auto predefined = make_boolean();
    return predefined;
}

}  // namespace data
