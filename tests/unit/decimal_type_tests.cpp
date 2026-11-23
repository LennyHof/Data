// Decimal normalization, integer digits, precision boundaries 1/65/66, scale
// validation, exact diagnostics, levels, compatibility, and the predefined
// form (FR-007, FR-008).

#include <gtest/gtest.h>

#include <stdexcept>

import data.type;
import data.type_id;
import data.type_level;
import data.decimal_type;
import data.integer_type;

namespace {

using data::DecimalType;
using data::TypeId;
using data::TypeLevel;

TEST(DecimalTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_decimal()->id(), TypeId::Decimal);
    EXPECT_EQ(data::make_decimal()->describe(), "Decimal(precision: None, scale: None)");
    EXPECT_EQ(data::make_decimal(10U, 2U)->describe(), "Decimal(precision: 10, scale: 2)");
}

// FR-007: precision without scale normalizes to scale zero.
TEST(DecimalTypeTests, PrecisionWithoutScaleNormalizesToScaleZero) {
    const auto type = data::make_decimal(10U);
    const auto decimal = type->as<DecimalType>();
    ASSERT_TRUE(decimal->precision().has_value());
    EXPECT_EQ(*decimal->precision(), 10U);
    ASSERT_TRUE(decimal->scale().has_value());
    EXPECT_EQ(*decimal->scale(), 0U);
}

// FR-007: integer digits derive as precision minus scale.
TEST(DecimalTypeTests, IntegerDigitsArePrecisionMinusScale) {
    const auto type = data::make_decimal(10U, 2U);
    const auto decimal = type->as<DecimalType>();
    ASSERT_TRUE(decimal->integer_digits().has_value());
    EXPECT_EQ(*decimal->integer_digits(), 8U);
    EXPECT_FALSE(data::make_decimal()->as<DecimalType>()->integer_digits().has_value());
}

// FR-007: precision boundaries 1 and 65 are valid; scale may equal precision.
TEST(DecimalTypeTests, PrecisionBoundariesAreValid) {
    EXPECT_NO_THROW((void)data::make_decimal(1U));
    EXPECT_NO_THROW((void)data::make_decimal(65U));
    EXPECT_NO_THROW((void)data::make_decimal(65U, 65U));
    EXPECT_NO_THROW((void)data::make_decimal(5U, 5U));
}

// FR-007: precision zero is rejected with the exact diagnostic.
TEST(DecimalTypeTests, RejectsPrecisionZero) {
    try {
        (void)data::make_decimal(0U);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "A decimal's precision has to be greater than or equal to 1");
    }
}

// FR-007: precision 66 is rejected with the exact substituted diagnostic.
TEST(DecimalTypeTests, RejectsPrecisionBeyondMaximum) {
    try {
        (void)data::make_decimal(66U);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "The precision 66 is greater than the maximum precision of 65.");
    }
}

// FR-007: scale without precision is rejected with the exact diagnostic.
TEST(DecimalTypeTests, RejectsScaleWithoutPrecision) {
    try {
        (void)data::make_decimal({}, 2U);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Must specify a precision when specifying a scale.");
    }
}

// FR-007: scale greater than precision is rejected with the exact substituted
// diagnostic.
TEST(DecimalTypeTests, RejectsScaleGreaterThanPrecision) {
    try {
        (void)data::make_decimal(5U, 6U);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "The scale 6 is greater than the precision 5.");
    }
}

// FR-007: Access when precision and scale are defined; Compare otherwise.
TEST(DecimalTypeTests, Levels) {
    EXPECT_EQ(data::make_decimal()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_decimal(10U)->level(), TypeLevel::Access);
    EXPECT_EQ(data::make_decimal(10U, 2U)->level(), TypeLevel::Access);
}

// FR-004: Decimal values are comparable.
TEST(DecimalTypeTests, ValuesAreComparable) {
    EXPECT_TRUE(data::make_decimal()->values_comparable());
    EXPECT_TRUE(data::make_decimal(10U, 2U)->values_comparable());
}

// FR-008: a requirement without precision accepts any Decimal.
TEST(DecimalTypeTests, RequirementWithoutPrecisionAcceptsAnyDecimal) {
    EXPECT_TRUE(data::make_decimal()->is_compatible_with(*data::decimal()));
    EXPECT_TRUE(data::make_decimal(10U, 2U)->is_compatible_with(*data::decimal()));
}

// FR-008: both specified: provided precision and scale must not exceed the
// required values.
TEST(DecimalTypeTests, ProvidedBoundsMustNotExceedRequiredBounds) {
    EXPECT_TRUE(data::make_decimal(8U, 2U)->is_compatible_with(*data::make_decimal(10U, 2U)));
    EXPECT_TRUE(data::make_decimal(10U, 2U)->is_compatible_with(*data::make_decimal(10U, 2U)));
    EXPECT_FALSE(data::make_decimal(11U, 2U)->is_compatible_with(*data::make_decimal(10U, 2U)));
    EXPECT_FALSE(data::make_decimal(10U, 3U)->is_compatible_with(*data::make_decimal(10U, 2U)));
}

// FR-008: a provided Decimal without precision never satisfies a precision
// requirement.
TEST(DecimalTypeTests, ProvidedWithoutPrecisionRejectedByPrecisionRequirement) {
    EXPECT_FALSE(data::decimal()->is_compatible_with(*data::make_decimal(10U, 2U)));
}

TEST(DecimalTypeTests, DecimalAndOtherKindsAreIncompatibleBothWays) {
    EXPECT_FALSE(data::decimal()->is_compatible_with(*data::integer()));
    EXPECT_FALSE(data::integer()->is_compatible_with(*data::decimal()));
}

// FR-022: the predefined form is unconstrained and shared.
TEST(DecimalTypeTests, PredefinedFormIsUnconstrained) {
    EXPECT_EQ(data::decimal()->id(), TypeId::Decimal);
    EXPECT_EQ(data::decimal()->describe(), "Decimal(precision: None, scale: None)");
    EXPECT_EQ(data::decimal()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::decimal().get(), data::decimal().get());
}

}  // namespace
