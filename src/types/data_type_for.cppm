module;

#include <concepts>
#include <cstdint>
#include <memory>
#include <stdfloat>
#include <string_view>

export module data.data_type_for;

import data.data_type;
import data.float_type;
import data.integer_type;
import data.string_type;

namespace data {

#if defined(__STDCPP_FLOAT32_T__) && defined(__STDCPP_FLOAT64_T__)
using ExactFloat32 = std::float32_t;
using ExactFloat64 = std::float64_t;
#else
using ExactFloat32 = float;
using ExactFloat64 = double;
static_assert(sizeof(ExactFloat32) == 4);
static_assert(sizeof(ExactFloat64) == 8);
#endif

/**
 * @brief A C++ value type with an exact predefined data type.
 */
export template <typename T>
concept supported_cpp_value =
    std::same_as<T, std::int8_t> ||
    std::same_as<T, std::int16_t> ||
    std::same_as<T, std::int32_t> ||
    std::same_as<T, std::int64_t> ||
    std::same_as<T, std::uint8_t> ||
    std::same_as<T, std::uint16_t> ||
    std::same_as<T, std::uint32_t> ||
    std::same_as<T, std::uint64_t> ||
    std::same_as<T, ExactFloat32> ||
    std::same_as<T, ExactFloat64> ||
    std::same_as<T, std::string_view> ||
    std::same_as<T, std::u8string_view>;

/**
 * @brief Return the predefined data type for a supported C++ value type.
 * @tparam T The exact supported C++ value type.
 * @return The predefined data type for the value.
 */
export template <supported_cpp_value T>
[[nodiscard]] auto data_type_for() -> std::shared_ptr<const DataType> {
    if constexpr (std::same_as<T, std::int8_t>) {
        return int8();
    } else if constexpr (std::same_as<T, std::int16_t>) {
        return int16();
    } else if constexpr (std::same_as<T, std::int32_t>) {
        return int32();
    } else if constexpr (std::same_as<T, std::int64_t>) {
        return int64();
    } else if constexpr (std::same_as<T, std::uint8_t>) {
        return uint8();
    } else if constexpr (std::same_as<T, std::uint16_t>) {
        return uint16();
    } else if constexpr (std::same_as<T, std::uint32_t>) {
        return uint32();
    } else if constexpr (std::same_as<T, std::uint64_t>) {
        return uint64();
    } else if constexpr (std::same_as<T, ExactFloat32>) {
        return float32();
    } else if constexpr (std::same_as<T, ExactFloat64>) {
        return float64();
    } else if constexpr (std::same_as<T, std::string_view>) {
        return byte_string();
    } else {
        return utf8_string();
    }
}

}  // namespace data
