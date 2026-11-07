module;

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

module data.storage;

import data.detail;

namespace data {

Storage::Storage(Mode mode, std::optional<std::size_t> value) : mode_(mode), value_(value) {
    validate();
}

auto mode_name(Storage::Mode mode) -> std::string_view {
    switch (mode) {
        case Storage::Mode::FixedSize: return "Fixed Size";
        case Storage::Mode::FixedCapacity: return "Fixed Capacity";
        case Storage::Mode::InitialCapacity: return "Initial Capacity";
        case Storage::Mode::VariableSize: return "Variable Size";
    }
    return "Unknown";
}

// Render the mode name with the numeric value in parentheses when one is
// defined, for example "Fixed Size(10)" (FR-005).
auto Storage::describe() const -> std::string {
    std::string text{mode_name(mode_)};
    if (value_.has_value()) {
        text += "(";
        text += std::to_string(*value_);
        text += ")";
    }
    return text;
}

// Reject invalid mode and value pairings with the exact diagnostics (FR-029).
void Storage::validate() const {
    // A size or capacity value is a count; reject zero before the mode checks.
    if (value_.has_value() && *value_ == 0) {
        detail::throw_invalid_definition(detail::kStorageValueZero);
    }
    switch (mode_) {
        case Mode::FixedSize:
            if (!value_.has_value()) {
                detail::throw_invalid_definition(detail::kFixedSizeWithoutValue);
            }
            break;
        case Mode::FixedCapacity:
            if (!value_.has_value()) {
                detail::throw_invalid_definition(detail::kFixedCapacityWithoutValue);
            }
            break;
        case Mode::InitialCapacity:
            if (!value_.has_value()) {
                detail::throw_invalid_definition(detail::kInitialCapacityWithoutValue);
            }
            break;
        case Mode::VariableSize:
            if (value_.has_value()) {
                detail::throw_invalid_definition(detail::kVariableSizeWithValue);
            }
            break;
    }
}

}  // namespace data
