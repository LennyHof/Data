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

}  // namespace data::detail
