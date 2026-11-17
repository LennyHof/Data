module;

#include <string_view>

export module data.ordering;

namespace data {

/// Ordering property values shared by Set elements and Map keys.
export enum class Ordering { Ordered, Unordered };

/**
 * @brief Return the display name for an ordering.
 * @param ordering The ordering.
 * @return The name, for example "Ordered".
 */
export [[nodiscard]] auto ordering_name(Ordering ordering) -> std::string_view;

}  // namespace data
