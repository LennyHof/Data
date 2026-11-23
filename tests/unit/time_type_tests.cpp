// Time mode names, mode-presence compatibility combinations, levels,
// comparability, and the three predefined forms (FR-010, FR-004).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.time_mode;
import data.time_type;
import data.date_type;

namespace {

using data::TimeMode;
using data::TimeType;
using data::TypeId;
using data::TypeLevel;

TEST(TimeTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_time()->id(), TypeId::Time);
    EXPECT_EQ(data::make_time()->describe(), "Time(mode: None)");
    EXPECT_EQ(data::make_time(TimeMode::Local)->describe(), "Time(mode: Local)");
    EXPECT_EQ(data::make_time(TimeMode::Zoned)->describe(), "Time(mode: Zoned)");
}

// FR-010: the mode property round-trips, and the mode names are exact.
TEST(TimeTypeTests, ModeNamesAreExact) {
    EXPECT_EQ(data::time_mode_name(TimeMode::Local), "Local");
    EXPECT_EQ(data::time_mode_name(TimeMode::Zoned), "Zoned");
    EXPECT_EQ(data::make_time(TimeMode::Local)->as<TimeType>()->mode(), TimeMode::Local);
    EXPECT_FALSE(data::make_time()->as<TimeType>()->mode().has_value());
}

// FR-010: Access when the mode is specified; Compare otherwise.
TEST(TimeTypeTests, Levels) {
    EXPECT_EQ(data::make_time()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_time(TimeMode::Local)->level(), TypeLevel::Access);
    EXPECT_EQ(data::make_time(TimeMode::Zoned)->level(), TypeLevel::Access);
}

// FR-004: Time values are comparable.
TEST(TimeTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_time()->values_comparable());
    EXPECT_TRUE(data::make_time(TimeMode::Zoned)->values_comparable());
}

// FR-010: a requirement without a mode accepts either provided mode.
TEST(TimeTypeTests, RequirementWithoutModeAcceptsAnyTime) {
    EXPECT_TRUE(data::make_time()->is_compatible_with(*data::time_type()));
    EXPECT_TRUE(data::make_time(TimeMode::Local)->is_compatible_with(*data::time_type()));
    EXPECT_TRUE(data::make_time(TimeMode::Zoned)->is_compatible_with(*data::time_type()));
}

// FR-010: a mode-specific requirement accepts only the same provided mode.
TEST(TimeTypeTests, ModeSpecificRequirementNeedsSameProvidedMode) {
    EXPECT_TRUE(data::local_time()->is_compatible_with(*data::local_time()));
    EXPECT_TRUE(data::zoned_time()->is_compatible_with(*data::zoned_time()));
    EXPECT_FALSE(data::zoned_time()->is_compatible_with(*data::local_time()));
    EXPECT_FALSE(data::local_time()->is_compatible_with(*data::zoned_time()));
    EXPECT_FALSE(data::time_type()->is_compatible_with(*data::local_time()));
    EXPECT_FALSE(data::time_type()->is_compatible_with(*data::zoned_time()));
}

TEST(TimeTypeTests, TimeAndOtherKindsAreIncompatibleBothWays) {
    EXPECT_FALSE(data::time_type()->is_compatible_with(*data::date()));
    EXPECT_FALSE(data::date()->is_compatible_with(*data::time_type()));
}

// FR-022: the three predefined forms have exactly the documented properties.
TEST(TimeTypeTests, PredefinedForms) {
    EXPECT_EQ(data::time_type()->describe(), "Time(mode: None)");
    EXPECT_EQ(data::time_type()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::local_time()->describe(), "Time(mode: Local)");
    EXPECT_EQ(data::local_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::zoned_time()->describe(), "Time(mode: Zoned)");
    EXPECT_EQ(data::zoned_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::time_type().get(), data::time_type().get());
}

}  // namespace
