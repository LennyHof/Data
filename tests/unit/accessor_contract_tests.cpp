#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

import data.accessor;
import data.data_type;
import data.int_accessor;
import data.uint_accessor;
import data.float_accessor;
import data.integer_type;
import data.float_type;

namespace {

static_assert(std::is_abstract_v<data::Accessor>);
static_assert(!std::is_default_constructible_v<data::Int>);
static_assert(!std::is_default_constructible_v<data::UInt>);
static_assert(!std::is_default_constructible_v<data::Float>);
static_assert(std::is_nothrow_move_constructible_v<data::Int>);
static_assert(std::is_nothrow_move_constructible_v<data::UInt>);
static_assert(std::is_nothrow_move_constructible_v<data::Float>);
static_assert(!std::is_move_assignable_v<data::Int>);
static_assert(!std::is_move_assignable_v<data::UInt>);
static_assert(!std::is_move_assignable_v<data::Float>);

TEST(AccessorContractTests, DirectValuesExposeExpectedTypes) {
    data::Int integer(10);
    data::UInt unsigned_integer(20);
    data::Float floating(30.0);

    EXPECT_EQ(integer.data_type(), data::int64());
    EXPECT_EQ(unsigned_integer.data_type(), data::uint64());
    EXPECT_EQ(floating.data_type(), data::float64());
}

TEST(AccessorContractTests, ReadOnlyTransitionIsPermanentAndIdempotent) {
    data::Int value(10);
    EXPECT_FALSE(value.is_read_only());
    value.set_read_only();
    value.set_read_only();
    EXPECT_TRUE(value.is_read_only());
    EXPECT_THROW(
        {
            try {
                value.set(11);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Unable to update a read-only value.");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(AccessorContractTests, CopyStartsMutableAndMovePreservesReadOnly) {
    data::Int source(10);
    source.set_read_only();

    data::Int copy(source);
    EXPECT_FALSE(copy.is_read_only());
    copy.set(12);
    EXPECT_EQ(copy.get(), 12);

    data::Int moved(std::move(source));
    EXPECT_TRUE(moved.is_read_only());
    EXPECT_THROW(moved.set(13), std::invalid_argument);
}

TEST(AccessorContractTests, EveryAccessorRejectsReadOnlyUpdatesWithoutChangingValue) {
    data::Int integer(10);
    data::UInt unsigned_integer(20);
    data::Float floating(30.0);
    integer.set_read_only();
    unsigned_integer.set_read_only();
    floating.set_read_only();

    const auto expect_read_only = [](auto update) {
        try {
            update();
            FAIL() << "Expected read-only update rejection";
        } catch (const std::invalid_argument& error) {
            EXPECT_STREQ(error.what(), "Unable to update a read-only value.");
        }
    };
    expect_read_only([&] { integer.set(11); });
    expect_read_only([&] { unsigned_integer.set(21); });
    expect_read_only([&] { floating.set(31.0); });
    EXPECT_EQ(integer.get(), 10);
    EXPECT_EQ(unsigned_integer.get(), 20);
    EXPECT_DOUBLE_EQ(floating.get(), 30.0);
}

}  // namespace
