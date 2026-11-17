// Boolean construction, same-type compatibility, Access level, comparability,
// and the predefined form (FR-006, FR-004).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.boolean_type;
import data.integer_type;

namespace {

using data::TypeId;
using data::TypeLevel;

TEST(BooleanTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_boolean()->id(), TypeId::Boolean);
    EXPECT_EQ(data::make_boolean()->describe(), "Boolean");
}

// FR-006: Boolean has no properties and is always Access-level.
TEST(BooleanTypeTests, AlwaysReportsAccess) {
    EXPECT_EQ(data::make_boolean()->level(), TypeLevel::Access);
}

// FR-004: Boolean values are comparable.
TEST(BooleanTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_boolean()->values_comparable());
}

// FR-006: any Boolean satisfies any required Boolean.
TEST(BooleanTypeTests, BooleanIsAlwaysCompatibleWithBoolean) {
    EXPECT_TRUE(data::make_boolean()->is_compatible_with(*data::make_boolean()));
    EXPECT_TRUE(data::boolean()->is_compatible_with(*data::boolean()));
}

TEST(BooleanTypeTests, BooleanAndOtherKindsAreIncompatibleBothWays) {
    EXPECT_FALSE(data::boolean()->is_compatible_with(*data::integer()));
    EXPECT_FALSE(data::integer()->is_compatible_with(*data::boolean()));
}

// FR-022: the predefined form is unconstrained and shared.
TEST(BooleanTypeTests, PredefinedFormIsUnconstrained) {
    EXPECT_EQ(data::boolean()->id(), TypeId::Boolean);
    EXPECT_EQ(data::boolean()->describe(), "Boolean");
    EXPECT_EQ(data::boolean()->level(), TypeLevel::Access);
    EXPECT_EQ(data::boolean().get(), data::boolean().get());
}

}  // namespace
