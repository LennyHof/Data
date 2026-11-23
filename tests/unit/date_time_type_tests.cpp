// DateTime mode names, mode-presence compatibility combinations, levels,
// comparability, and the three predefined forms (FR-010, FR-004).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.time_mode;
import data.date_time_type;
import data.time_type;

namespace {

using data::DateTimeType;
using data::TimeMode;
using data::TypeId;
using data::TypeLevel;

TEST(DateTimeTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_date_time()->id(), TypeId::DateTime);
    EXPECT_EQ(data::make_date_time()->describe(), "DateTime(mode: None)");
    EXPECT_EQ(data::make_date_time(TimeMode::Local)->describe(), "DateTime(mode: Local)");
    EXPECT_EQ(data::make_date_time(TimeMode::Zoned)->describe(), "DateTime(mode: Zoned)");
}

// FR-010: the mode property round-trips.
TEST(DateTimeTypeTests, ModeRoundTrips) {
    EXPECT_EQ(data::make_date_time(TimeMode::Zoned)->as<DateTimeType>()->mode(), TimeMode::Zoned);
    EXPECT_FALSE(data::make_date_time()->as<DateTimeType>()->mode().has_value());
}

// FR-010: Access when the mode is specified; Compare otherwise.
TEST(DateTimeTypeTests, Levels) {
    EXPECT_EQ(data::make_date_time()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_date_time(TimeMode::Local)->level(), TypeLevel::Access);
    EXPECT_EQ(data::make_date_time(TimeMode::Zoned)->level(), TypeLevel::Access);
}

// FR-004: DateTime values are comparable.
TEST(DateTimeTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_date_time()->values_comparable());
    EXPECT_TRUE(data::make_date_time(TimeMode::Local)->values_comparable());
}

// FR-010: a requirement without a mode accepts either provided mode.
TEST(DateTimeTypeTests, RequirementWithoutModeAcceptsAnyDateTime) {
    EXPECT_TRUE(data::make_date_time()->is_compatible_with(*data::date_time()));
    EXPECT_TRUE(data::local_date_time()->is_compatible_with(*data::date_time()));
    EXPECT_TRUE(data::zoned_date_time()->is_compatible_with(*data::date_time()));
}

// FR-010: a mode-specific requirement accepts only the same provided mode.
TEST(DateTimeTypeTests, ModeSpecificRequirementNeedsSameProvidedMode) {
    EXPECT_TRUE(data::local_date_time()->is_compatible_with(*data::local_date_time()));
    EXPECT_TRUE(data::zoned_date_time()->is_compatible_with(*data::zoned_date_time()));
    EXPECT_FALSE(data::zoned_date_time()->is_compatible_with(*data::local_date_time()));
    EXPECT_FALSE(data::local_date_time()->is_compatible_with(*data::zoned_date_time()));
    EXPECT_FALSE(data::date_time()->is_compatible_with(*data::local_date_time()));
    EXPECT_FALSE(data::date_time()->is_compatible_with(*data::zoned_date_time()));
}

// Time and DateTime are different kinds and are incompatible both ways.
TEST(DateTimeTypeTests, DateTimeAndTimeAreIncompatibleBothWays) {
    EXPECT_FALSE(data::date_time()->is_compatible_with(*data::time_type()));
    EXPECT_FALSE(data::time_type()->is_compatible_with(*data::date_time()));
}

// FR-022: the three predefined forms have exactly the documented properties.
TEST(DateTimeTypeTests, PredefinedForms) {
    EXPECT_EQ(data::date_time()->describe(), "DateTime(mode: None)");
    EXPECT_EQ(data::date_time()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::local_date_time()->describe(), "DateTime(mode: Local)");
    EXPECT_EQ(data::local_date_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::zoned_date_time()->describe(), "DateTime(mode: Zoned)");
    EXPECT_EQ(data::zoned_date_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::date_time().get(), data::date_time().get());
}

}  // namespace
