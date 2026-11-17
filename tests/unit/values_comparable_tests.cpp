// Complete values-comparable matrix for every concrete type and category,
// including the constraint-dependent Collection, Set, and Map cases
// (FR-004, FR-005, SC-004).

#include <gtest/gtest.h>

import data.type;
import data.ordering;
import data.boolean_type;
import data.integer_type;
import data.float_type;
import data.decimal_type;
import data.string_type;
import data.date_type;
import data.time_type;
import data.date_time_type;
import data.duration_type;
import data.list_type;
import data.set_type;
import data.map_type;
import data.sequence_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

namespace {

using data::Ordering;

// FR-004: all primitive values are comparable.
TEST(ValuesComparableTests, PrimitiveValuesAreComparable) {
    EXPECT_TRUE(data::boolean()->values_comparable());
    EXPECT_TRUE(data::integer()->values_comparable());
    EXPECT_TRUE(data::floating()->values_comparable());
    EXPECT_TRUE(data::decimal()->values_comparable());
    EXPECT_TRUE(data::string()->values_comparable());
    EXPECT_TRUE(data::date()->values_comparable());
    EXPECT_TRUE(data::time_type()->values_comparable());
    EXPECT_TRUE(data::date_time()->values_comparable());
    EXPECT_TRUE(data::duration()->values_comparable());
}

// FR-004: List values are comparable; Sequence values are not.
TEST(ValuesComparableTests, ListComparableSequenceNot) {
    EXPECT_TRUE(data::list()->values_comparable());
    EXPECT_TRUE(data::make_list(data::int32())->values_comparable());
    EXPECT_FALSE(data::sequence()->values_comparable());
    EXPECT_FALSE(data::make_sequence(data::int32())->values_comparable());
}

// FR-015: Set values are comparable only when ordered with a specified
// comparable element type.
TEST(ValuesComparableTests, SetComparabilityDependsOnConstraints) {
    EXPECT_FALSE(data::set()->values_comparable());
    EXPECT_FALSE(data::ordered_set()->values_comparable());
    EXPECT_FALSE(data::unordered_set()->values_comparable());
    EXPECT_FALSE(data::make_set(data::int32())->values_comparable());
    EXPECT_TRUE(data::make_set(data::int32(), Ordering::Ordered)->values_comparable());
    EXPECT_FALSE(data::make_set(data::int32(), Ordering::Unordered)->values_comparable());
}

// FR-018: Map values are comparable only when key and value types are
// specified and both are comparable.
TEST(ValuesComparableTests, MapComparabilityDependsOnConstraints) {
    EXPECT_FALSE(data::map()->values_comparable());
    EXPECT_FALSE(data::make_map(data::int32())->values_comparable());
    EXPECT_FALSE(data::make_map(nullptr, data::int32())->values_comparable());
    EXPECT_TRUE(data::make_map(data::int32(), data::utf8_string())->values_comparable());
    EXPECT_FALSE(data::make_map(data::int32(), data::sequence())->values_comparable());
}

// FR-005: Numeric is comparable; Sequenceable is not.
TEST(ValuesComparableTests, NumericComparableSequenceableNot) {
    EXPECT_TRUE(data::numeric()->values_comparable());
    EXPECT_FALSE(data::sequenceable()->values_comparable());
    EXPECT_FALSE(data::make_sequenceable(data::int32())->values_comparable());
}

// FR-005: Collection is comparable only when its element constraint is
// specified and comparable.
TEST(ValuesComparableTests, CollectionComparabilityDependsOnConstraint) {
    EXPECT_FALSE(data::collection()->values_comparable());
    EXPECT_TRUE(data::make_collection(data::int32())->values_comparable());
    EXPECT_FALSE(data::make_collection(data::sequence())->values_comparable());
}

// Nested composite comparability propagates through Set and Map constraints.
TEST(ValuesComparableTests, NestedComparabilityPropagates) {
    const auto comparable_set = data::make_set(data::int32(), Ordering::Ordered);
    EXPECT_TRUE(data::make_map(comparable_set, data::int32())->values_comparable());
    const auto non_comparable_set = data::make_set(data::int32(), Ordering::Unordered);
    EXPECT_FALSE(data::make_map(non_comparable_set, data::int32())->values_comparable());
    EXPECT_TRUE(data::make_set(comparable_set, Ordering::Ordered)->values_comparable());
}

}  // namespace
