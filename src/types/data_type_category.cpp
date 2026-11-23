module;

#include <algorithm>
#include <optional>
#include <string>

module data.data_type_category;

import data.type_id;
import data.type;
import data.compatibility;
import data.detail;

namespace data {

auto DataTypeCategory::check_provided_type(const Type& provided) const -> CompatibilityResult {
    if (const auto* provided_category = dynamic_cast<const DataTypeCategory*>(&provided)) {
        return check_provided_category(*provided_category);
    }
    if (const auto* provided_data_type = dynamic_cast<const DataType*>(&provided)) {
        return check_provided_data_type(*provided_data_type);
    }
    return detail::incompatible_result(
        provided.describe(), describe(), "the provided type is not a data type or category");
}

auto DataTypeCategory::includes(TypeId kind) const -> bool {
    auto member_kinds = members();
    return std::ranges::find(member_kinds, kind) != member_kinds.end();
}

// A category is included in another when every kind it represents is
// included in the other (FR-027).
auto DataTypeCategory::includes_all(const DataTypeCategory& other) const -> bool {
    return std::ranges::all_of(other.members(), [this](TypeId kind) { return includes(kind); });
}

}  // namespace data
