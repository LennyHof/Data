module;

#include <memory>
#include <string>

module data.date_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

// Date has no properties, so it is always Access-level and its values are
// comparable (FR-009, FR-004).
DateType::DateType()
    : PrimitiveType(kTypeId, TypeLevel::Access, true, AccessorId::Date) {}

// Any provided Date satisfies any required Date (FR-009).
auto DateType::check_provided(const DataType& provided) const -> CompatibilityResult {
    if (provided.id() != kTypeId) {
        return kind_mismatch_result(provided, *this);
    }
    return detail::compatible_result();
}

// Date has no properties and renders as its type ID name alone.
auto DateType::build_description() const -> std::string { return "Date"; }

auto make_date() -> std::shared_ptr<const DateType> {
    return std::make_shared<const DateType>();
}

// Predefined unconstrained Date (FR-009, FR-022).
auto date() -> std::shared_ptr<const DateType> {
    static const auto predefined = make_date();
    return predefined;
}

}  // namespace data
