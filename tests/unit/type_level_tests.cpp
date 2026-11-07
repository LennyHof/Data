// Full type-level decision matrix: every kind, each missing required property,
// categories, and nested element levels (FR-021..023, FR-028).

#include <gtest/gtest.h>

import data.type;
import data.type_level;
import data.storage;
import data.integer_type;
import data.float_type;
import data.string_type;
import data.list_type;
import data.sequence_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

namespace {

using data::IntegerEncoding;
using data::IntegerStorage;
using data::FloatStorage;
using data::Storage;
using data::StringEncoding;
using data::TypeLevel;

// Integer (FR-022): Access only when both encoding and storage are specified.
TEST(TypeLevelTests, IntegerLevels) {
    EXPECT_EQ(data::make_integer()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_integer(IntegerEncoding::Signed)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_integer({}, IntegerStorage::B32)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_integer(IntegerEncoding::Signed, IntegerStorage::B32)->level(),
              TypeLevel::Access);
}

// Float (FR-022): Access only when storage is specified.
TEST(TypeLevelTests, FloatLevels) {
    EXPECT_EQ(data::make_float()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_float(FloatStorage::B64)->level(), TypeLevel::Access);
}

// String (FR-022): Access only when both encoding and storage are specified.
TEST(TypeLevelTests, StringLevels) {
    EXPECT_EQ(data::make_string()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_string(StringEncoding::Byte)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_string({}, Storage(Storage::Mode::VariableSize))->level(),
              TypeLevel::Compare);
    EXPECT_EQ(
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::VariableSize))->level(),
        TypeLevel::Access);
}

// List (FR-023): Access only when storage and an Access-level element type are
// specified.
TEST(TypeLevelTests, ListLevels) {
    EXPECT_EQ(data::make_list()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_list(data::int32())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_list(data::integer(), Storage(Storage::Mode::VariableSize))->level(),
              TypeLevel::Compare);
    EXPECT_EQ(data::make_list(data::int32(), Storage(Storage::Mode::VariableSize))->level(),
              TypeLevel::Access);
}

// Sequence (FR-023): Access only when the element type is specified and
// Access-level.
TEST(TypeLevelTests, SequenceLevels) {
    EXPECT_EQ(data::make_sequence()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(data::integer())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(data::int32())->level(), TypeLevel::Access);
}

// Categories (FR-028): every category reports Compare.
TEST(TypeLevelTests, CategoryLevels) {
    EXPECT_EQ(data::make_numeric()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_collection()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_collection(data::int32())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequenceable()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequenceable(data::int32())->level(), TypeLevel::Compare);
}

// FR-021: a type that contains a category reports Compare, even nested.
TEST(TypeLevelTests, CategoryContainingTypesReportCompare) {
    const auto list_of_numeric =
        data::make_list(data::numeric(), Storage(Storage::Mode::VariableSize));
    EXPECT_EQ(list_of_numeric->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(data::collection())->level(), TypeLevel::Compare);
}

// Nested element levels propagate through composites.
TEST(TypeLevelTests, NestedElementLevelsPropagate) {
    const auto access_inner = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 4));
    EXPECT_EQ(data::make_list(access_inner, Storage(Storage::Mode::VariableSize))->level(),
              TypeLevel::Access);
    const auto compare_inner = data::make_list(data::int32());
    EXPECT_EQ(data::make_list(compare_inner, Storage(Storage::Mode::VariableSize))->level(),
              TypeLevel::Compare);
    // A Sequence with a Compare-level element reports Compare.
    EXPECT_EQ(data::make_sequence(compare_inner)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(access_inner)->level(), TypeLevel::Access);
}

}  // namespace
