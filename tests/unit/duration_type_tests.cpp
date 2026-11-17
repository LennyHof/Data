// Duration group/resolution validity across all boundaries, exact
// diagnostics, equal-or-finer compatibility, levels, comparability, and the
// three predefined forms (FR-011, FR-012, FR-013, FR-004).

#include <gtest/gtest.h>

#include <stdexcept>

import data.type;
import data.type_id;
import data.type_level;
import data.duration_type;
import data.date_type;

namespace {

using data::DurationResolution;
using data::DurationType;
using data::DurationUnitGroup;
using data::TypeId;
using data::TypeLevel;

constexpr auto kYearToMonth = DurationUnitGroup::YearToMonth;
constexpr auto kDayToSecond = DurationUnitGroup::DayToSecond;

TEST(DurationTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_duration()->id(), TypeId::Duration);
    EXPECT_EQ(data::make_duration()->describe(), "Duration(unit group: None, resolution: None)");
    EXPECT_EQ(data::make_duration(kYearToMonth, DurationResolution::Month)->describe(),
              "Duration(unit group: Year To Month, resolution: Month)");
    EXPECT_EQ(data::make_duration(kDayToSecond)->describe(),
              "Duration(unit group: Day To Second, resolution: None)");
}

// FR-011: year-to-month admits Year and Month; day-to-second admits
// Day through Nanosecond.
TEST(DurationTypeTests, ValidGroupResolutionPairs) {
    EXPECT_NO_THROW((void)data::make_duration(kYearToMonth, DurationResolution::Year));
    EXPECT_NO_THROW((void)data::make_duration(kYearToMonth, DurationResolution::Month));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Day));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Hour));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Minute));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Second));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Millisecond));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Microsecond));
    EXPECT_NO_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Nanosecond));
}

// FR-011: a resolution without a group is rejected with the exact diagnostic.
TEST(DurationTypeTests, RejectsResolutionWithoutGroup) {
    try {
        (void)data::make_duration({}, DurationResolution::Second);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(),
                     "Duration resolution specified without a specified duration unit group.");
    }
}

// FR-011: year-to-month rejects Day..Nanosecond with the exact substituted
// diagnostic.
TEST(DurationTypeTests, YearToMonthRejectsDayToSecondResolutions) {
    constexpr DurationResolution kRejected[] = {
        DurationResolution::Day,         DurationResolution::Hour,
        DurationResolution::Minute,      DurationResolution::Second,
        DurationResolution::Millisecond, DurationResolution::Microsecond,
        DurationResolution::Nanosecond};
    for (const auto resolution : kRejected) {
        EXPECT_THROW((void)data::make_duration(kYearToMonth, resolution), std::invalid_argument);
    }
    try {
        (void)data::make_duration(kYearToMonth, DurationResolution::Day);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(),
                     "Duration resolution Day is not compatible with a year-to-month duration.");
    }
}

// FR-011: day-to-second rejects Year and Month with the exact substituted
// diagnostic.
TEST(DurationTypeTests, DayToSecondRejectsYearToMonthResolutions) {
    EXPECT_THROW((void)data::make_duration(kDayToSecond, DurationResolution::Year),
                 std::invalid_argument);
    try {
        (void)data::make_duration(kDayToSecond, DurationResolution::Month);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(),
                     "Duration resolution Month is not compatible with a day-to-second duration.");
    }
}

// FR-012: Access when the group is specified; Compare otherwise.
TEST(DurationTypeTests, Levels) {
    EXPECT_EQ(data::make_duration()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_duration(kYearToMonth)->level(), TypeLevel::Access);
    EXPECT_EQ(data::make_duration(kDayToSecond, DurationResolution::Second)->level(),
              TypeLevel::Access);
}

// FR-012: Duration values are comparable.
TEST(DurationTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_duration()->values_comparable());
    EXPECT_TRUE(data::make_duration(kDayToSecond)->values_comparable());
}

// FR-012: a requirement without a group accepts any Duration.
TEST(DurationTypeTests, RequirementWithoutGroupAcceptsAnyDuration) {
    EXPECT_TRUE(data::make_duration()->is_compatible_with(*data::duration()));
    EXPECT_TRUE(data::year_to_month_duration()->is_compatible_with(*data::duration()));
    EXPECT_TRUE(data::make_duration(kDayToSecond, DurationResolution::Nanosecond)
                    ->is_compatible_with(*data::duration()));
}

// FR-012: the provided group must be present and match the required group.
TEST(DurationTypeTests, GroupsMustMatch) {
    EXPECT_TRUE(
        data::year_to_month_duration()->is_compatible_with(*data::year_to_month_duration()));
    EXPECT_FALSE(
        data::day_to_second_duration()->is_compatible_with(*data::year_to_month_duration()));
    EXPECT_FALSE(data::duration()->is_compatible_with(*data::year_to_month_duration()));
}

// FR-012: equal or finer provided resolutions satisfy; coarser or missing
// provided resolutions do not.
TEST(DurationTypeTests, EqualOrFinerResolutionSatisfies) {
    const auto required = data::make_duration(kDayToSecond, DurationResolution::Second);
    EXPECT_TRUE(data::make_duration(kDayToSecond, DurationResolution::Second)
                    ->is_compatible_with(*required));
    EXPECT_TRUE(data::make_duration(kDayToSecond, DurationResolution::Millisecond)
                    ->is_compatible_with(*required));
    EXPECT_TRUE(data::make_duration(kDayToSecond, DurationResolution::Nanosecond)
                    ->is_compatible_with(*required));
    EXPECT_FALSE(data::make_duration(kDayToSecond, DurationResolution::Minute)
                     ->is_compatible_with(*required));
    EXPECT_FALSE(data::day_to_second_duration()->is_compatible_with(*required));
}

// FR-012: equal-or-finer also holds within the year-to-month group.
TEST(DurationTypeTests, YearToMonthResolutionsCompare) {
    const auto required = data::make_duration(kYearToMonth, DurationResolution::Month);
    EXPECT_TRUE(
        data::make_duration(kYearToMonth, DurationResolution::Month)->is_compatible_with(*required));
    const auto year_required = data::make_duration(kYearToMonth, DurationResolution::Year);
    EXPECT_TRUE(data::make_duration(kYearToMonth, DurationResolution::Month)
                    ->is_compatible_with(*year_required));
    EXPECT_FALSE(data::make_duration(kYearToMonth, DurationResolution::Year)
                     ->is_compatible_with(*required));
}

TEST(DurationTypeTests, DurationAndOtherKindsAreIncompatibleBothWays) {
    EXPECT_FALSE(data::duration()->is_compatible_with(*data::date()));
    EXPECT_FALSE(data::date()->is_compatible_with(*data::duration()));
}

// FR-013: the three predefined forms have exactly the documented properties.
TEST(DurationTypeTests, PredefinedForms) {
    EXPECT_EQ(data::duration()->describe(), "Duration(unit group: None, resolution: None)");
    EXPECT_EQ(data::duration()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::year_to_month_duration()->describe(),
              "Duration(unit group: Year To Month, resolution: None)");
    EXPECT_EQ(data::year_to_month_duration()->level(), TypeLevel::Access);
    EXPECT_EQ(data::day_to_second_duration()->describe(),
              "Duration(unit group: Day To Second, resolution: None)");
    EXPECT_EQ(data::day_to_second_duration()->level(), TypeLevel::Access);
    EXPECT_EQ(data::duration().get(), data::duration().get());
}

}  // namespace
