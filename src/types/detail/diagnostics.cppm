module;

#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

export module data.detail:diagnostics;

import data.compatibility;

namespace data::detail {

// Mandated diagnostic texts for invalid type definitions (FR-012, FR-017, FR-029).
export inline constexpr std::string_view kFixedSizeUtf8String =
    "Fixed-sized storage is unavailable for UTF-8 strings";
export inline constexpr std::string_view kListStorageWithoutElementType =
    "List storage is specified, but not element type";
export inline constexpr std::string_view kStorageValueZero =
    "Storage size or capacity must be greater than zero";
export inline constexpr std::string_view kFixedSizeWithoutValue =
    "Fixed Size storage is specified, but not its size";
export inline constexpr std::string_view kFixedCapacityWithoutValue =
    "Fixed Capacity storage is specified, but not its capacity";
export inline constexpr std::string_view kInitialCapacityWithoutValue =
    "Initial Capacity storage is specified, but not its capacity";
export inline constexpr std::string_view kVariableSizeWithValue =
    "Variable Size storage does not accept a size or capacity value";

// Mandated diagnostic texts for invalid Phase 2 type definitions
// (FR-007, FR-011, FR-014, FR-017). %1 and %2 are substitution placeholders.
export inline constexpr std::string_view kDecimalPrecisionTooSmall =
    "A decimal's precision has to be greater than or equal to 1";
export inline constexpr std::string_view kScaleWithoutPrecision =
    "Must specify a precision when specifying a scale.";
export inline constexpr std::string_view kScaleGreaterThanPrecision =
    "The scale %1 is greater than the precision %2.";
export inline constexpr std::string_view kPrecisionTooLarge =
    "The precision %1 is greater than the maximum precision of 65.";
export inline constexpr std::string_view kResolutionWithoutUnitGroup =
    "Duration resolution specified without a specified duration unit group.";
export inline constexpr std::string_view kResolutionNotYearToMonth =
    "Duration resolution %1 is not compatible with a year-to-month duration.";
export inline constexpr std::string_view kResolutionNotDayToSecond =
    "Duration resolution %1 is not compatible with a day-to-second duration.";
export inline constexpr std::string_view kOrderedSetElementNotComparable =
    "An ordered set requires an element type that is comparable, but the specified element type "
    "%1 is not supported for comparison.";
export inline constexpr std::string_view kOrderedMapKeyNotComparable =
    "An ordered map requires a key type that is comparable, but the specified key type %1 is not "
    "supported for comparison.";

/**
 * @brief Substitute the %1 and %2 placeholders in a mandated diagnostic text.
 * @param text The diagnostic text that carries the placeholders.
 * @param arg1 The replacement for %1.
 * @param arg2 The replacement for %2; empty when the text has no %2.
 * @return The diagnostic text with the placeholders replaced.
 */
export [[nodiscard]] auto substitute(std::string_view text, std::string_view arg1,
                                     std::string_view arg2 = {}) -> std::string {
    std::string result{text};
    const auto replace = [&result](std::string_view placeholder, std::string_view value) {
        const auto position = result.find(placeholder);
        if (position != std::string::npos) {
            result.replace(position, placeholder.size(), value);
        }
    };
    replace("%1", arg1);
    replace("%2", arg2);
    return result;
}

/**
 * @brief Reject an invalid type definition.
 * @param diagnostic The exact diagnostic text to report.
 * @throws std::invalid_argument Always; carries the diagnostic text.
 */
export [[noreturn]] void throw_invalid_definition(std::string_view diagnostic) {
    throw std::invalid_argument(std::string{diagnostic});
}

/**
 * @brief Create a success result with no diagnostic details.
 */
export [[nodiscard]] auto compatible_result() -> CompatibilityResult {
    return {true, {}};
}

/**
 * @brief Create a failure result that names both types and the failing rule.
 * @param provided_description The description of the provided type.
 * @param required_description The description of the required type.
 * @param reason The reason for the incompatibility.
 */
export [[nodiscard]] auto incompatible_result(const std::string& provided_description,
                                              const std::string& required_description,
                                              std::string_view reason) -> CompatibilityResult {
    // The report contains the FR-005 descriptions of both types at the
    // failing position (FR-006).
    std::string details = "Provided type ";
    details += provided_description;
    details += " is not compatible with required type ";
    details += required_description;
    details += ": ";
    details += reason;
    details += ".";
    return {false, std::move(details)};
}

/**
 * @brief Wrap an element failure with its nested element position.
 * @param provided_owner_name Type ID name of the provided type that owns the element.
 * @param required_owner_name Type ID name of the required type that owns the element.
 * @param element_details The failure details reported at the element position.
 */
export [[nodiscard]] auto element_position_result(std::string_view provided_owner_name,
                                                  std::string_view required_owner_name,
                                                  const std::string& element_details)
    -> CompatibilityResult {
    // State the nested element position for failures inside an element type (FR-006).
    std::string details = "In the element type of the provided ";
    details += provided_owner_name;
    details += " and the required ";
    details += required_owner_name;
    details += ": ";
    details += element_details;
    return {false, std::move(details)};
}

/**
 * @brief Wrap a nested type failure with its position and role.
 * @param role The nested type's role, for example "key type" or "value type".
 * @param provided_owner_name Type ID name of the provided type that owns the nested type.
 * @param required_owner_name Type ID name of the required type that owns the constraint.
 * @param nested_details The failure details reported at the nested position.
 */
export [[nodiscard]] auto nested_position_result(std::string_view role,
                                                 std::string_view provided_owner_name,
                                                 std::string_view required_owner_name,
                                                 const std::string& nested_details)
    -> CompatibilityResult {
    // State the nested position for failures inside a key or value type (FR-017).
    std::string details = "In the ";
    details += role;
    details += " of the provided ";
    details += provided_owner_name;
    details += " and the required ";
    details += required_owner_name;
    details += ": ";
    details += nested_details;
    return {false, std::move(details)};
}

}  // namespace data::detail
