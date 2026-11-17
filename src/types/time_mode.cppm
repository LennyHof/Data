module;

#include <string_view>

export module data.time_mode;

namespace data {

/// Time mode property values shared by Time and DateTime.
export enum class TimeMode { Local, Zoned };

/**
 * @brief Return the display name for a time mode.
 * @param mode The time mode.
 * @return The name, for example "Local".
 */
export [[nodiscard]] auto time_mode_name(TimeMode mode) -> std::string_view;

}  // namespace data
