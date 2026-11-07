module;

#include <string>

module data.data_type;

import data.type_id;
import data.compatibility;
import data.detail;

namespace data {

// Build the FR-005 description once and return the cached copy afterward.
auto DataType::describe() const -> const std::string& {
    return cache_.get([this] { return build_description(); });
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
