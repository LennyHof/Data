module;

#include <optional>
#include <string>

module data.data_type;

import data.type_id;
import data.compatibility;
import data.type;
import data.accessor_id;
import data.detail;

namespace data {

DataType::DataType(TypeId id, TypeLevel level, bool values_comparable,
                   std::optional<AccessorId> accessor_id)
    : Type(id, level, values_comparable, accessor_id) {}

auto DataType::check_provided_type(const Type& provided) const -> CompatibilityResult {
    const auto* provided_data_type = dynamic_cast<const DataType*>(&provided);
    if (provided_data_type == nullptr) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "a provided category cannot satisfy a concrete required data type");
    }
    return check_provided(*provided_data_type);
}

// Data types of different kinds are incompatible (FR-008, FR-014).
auto kind_mismatch_result(const DataType& provided, const DataType& required)
    -> CompatibilityResult {
    std::string reason = "the provided type kind ";
    reason += type_id_name(provided.id());
    reason += " does not match the required type kind ";
    reason += type_id_name(required.id());
    return detail::incompatible_result(provided.describe(), required.describe(), reason);
}

}  // namespace data
