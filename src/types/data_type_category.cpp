module;

#include <algorithm>
#include <string>

module data.data_type_category;

import data.type_id;
import data.detail;

namespace data {

// Build the FR-005 description once and return the cached copy afterward.
auto DataTypeCategory::describe() const -> const std::string& {
    return cache_.get([this] { return build_description(); });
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
