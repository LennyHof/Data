#include <gtest/gtest.h>

#include <concepts>
#include <cstdint>
#include <stdfloat>
#include <string>

import data.data_type_for;
import data.float_type;
import data.integer_type;
import data.string_type;

namespace {

static_assert(data::supported_cpp_value<std::int8_t>);
static_assert(data::supported_cpp_value<std::int16_t>);
static_assert(data::supported_cpp_value<std::int32_t>);
static_assert(data::supported_cpp_value<std::int64_t>);
static_assert(data::supported_cpp_value<std::uint8_t>);
static_assert(data::supported_cpp_value<std::uint16_t>);
static_assert(data::supported_cpp_value<std::uint32_t>);
static_assert(data::supported_cpp_value<std::uint64_t>);
static_assert(data::supported_cpp_value<float>);
static_assert(data::supported_cpp_value<double>);
static_assert(!data::supported_cpp_value<bool>);
static_assert(!data::supported_cpp_value<long double>);
static_assert(!data::supported_cpp_value<std::string>);
static_assert(data::supported_cpp_value<std::string_view>);
static_assert(data::supported_cpp_value<std::u8string_view>);

TEST(DataTypeForTests, ReturnsEveryExactPredefinedIntegerType) {
    EXPECT_EQ(data::data_type_for<std::int8_t>(), data::int8());
    EXPECT_EQ(data::data_type_for<std::int16_t>(), data::int16());
    EXPECT_EQ(data::data_type_for<std::int32_t>(), data::int32());
    EXPECT_EQ(data::data_type_for<std::int64_t>(), data::int64());
    EXPECT_EQ(data::data_type_for<std::uint8_t>(), data::uint8());
    EXPECT_EQ(data::data_type_for<std::uint16_t>(), data::uint16());
    EXPECT_EQ(data::data_type_for<std::uint32_t>(), data::uint32());
    EXPECT_EQ(data::data_type_for<std::uint64_t>(), data::uint64());
}

TEST(DataTypeForTests, ReturnsEveryExactPredefinedFloatingType) {
    EXPECT_EQ(data::data_type_for<float>(), data::float32());
    EXPECT_EQ(data::data_type_for<double>(), data::float64());
}

TEST(DataTypeForTests, ReturnsPredefinedStringViewTypes) {
    EXPECT_EQ(data::data_type_for<std::string_view>(), data::byte_string());
    EXPECT_EQ(data::data_type_for<std::u8string_view>(), data::utf8_string());
}

}  // namespace
