module;

#include <string>

export module data.compatibility;

namespace data {

/**
 * @brief Result of a detailed compatibility check.
 */
export struct CompatibilityResult {
    bool compatible;      ///< True when the provided type satisfies the required type.
    std::string details;  ///< Empty when compatible; reports the first incompatibility found on failure.
};

}  // namespace data
