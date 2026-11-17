// Date construction, same-type compatibility, Access level, comparability,
// and the predefined form (FR-009, FR-004).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.date_type;
import data.integer_type;

namespace {

using data::TypeId;
using data::TypeLevel;

TEST(DateTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_date()->id(), TypeId::Date);
    EXPECT_EQ(data::make_date()->describe(), "Date");
}

// FR-009: Date has no properties and is always Access-level.
TEST(DateTypeTests, AlwaysReportsAccess) {
    EXPECT_EQ(data::make_date()->level(), TypeLevel::Access);
}

// FR-004: Date values are comparable.
TEST(DateTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_date()->values_comparable());
}

// FR-009: any Date satisfies any required Date.
TEST(DateTypeTests, DateIsAlwaysCompatibleWithDate) {
    EXPECT_TRUE(data::make_date()->is_compatible_with(*data::make_date()));
    EXPECT_TRUE(data::date()->is_compatible_with(*data::date()));
}

TEST(DateTypeTests, DateAndOtherKindsAreIncompatibleBothWays) {
    EXPECT_FALSE(data::date()->is_compatible_with(*data::integer()));
    EXPECT_FALSE(data::integer()->is_compatible_with(*data::date()));
}

// FR-022: the predefined form is unconstrained and shared.
TEST(DateTypeTests, PredefinedFormIsUnconstrained) {
    EXPECT_EQ(data::date()->id(), TypeId::Date);
    EXPECT_EQ(data::date()->describe(), "Date");
    EXPECT_EQ(data::date()->level(), TypeLevel::Access);
    EXPECT_EQ(data::date().get(), data::date().get());
}

}  // namespace
