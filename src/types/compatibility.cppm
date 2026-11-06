module;

#include <string>
#include <string_view>
#include <utility>

export module data.compatibility;

namespace data {

/**
 * @brief Result of a detailed compatibility check (FR-006).
 */
export struct CompatibilityResult {
    bool compatible;      ///< True when the provided type satisfies the required type.
    std::string details;  ///< Empty on success; the first incompatibility found on failure.
};

/**
 * @brief Create a success result with no diagnostic details.
 */
export [[nodiscard]] auto compatible_result() -> CompatibilityResult {
    return {true, {}};
}

/**
 * @brief Create a failure result that names both types and the failing rule.
 * @param provided_description The FR-005 description of the provided type.
 * @param required_description The FR-005 description of the required type.
 * @param reason The reason for the incompatibility.
 */
export [[nodiscard]] auto incompatible_result(const std::string& provided_description,
                                              const std::string& required_description,
                                              std::string_view reason) -> CompatibilityResult {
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
 * @brief Wrap an element failure with its nested element position (FR-006).
 * @param provided_owner_name Short name of the provided type that owns the element.
 * @param required_owner_name Short name of the required type that owns the element.
 * @param element_details The failure details reported at the element position.
 */
export [[nodiscard]] auto element_position_result(std::string_view provided_owner_name,
                                                  std::string_view required_owner_name,
                                                  const std::string& element_details)
    -> CompatibilityResult {
    std::string details = "In the element type of the provided ";
    details += provided_owner_name;
    details += " and the required ";
    details += required_owner_name;
    details += ": ";
    details += element_details;
    return {false, std::move(details)};
}

}  // namespace data
