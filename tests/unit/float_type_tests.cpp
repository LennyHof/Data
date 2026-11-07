// Float construction, properties, level, description, predefined forms
// (FR-010, FR-013, FR-022), and storage-direction compatibility (FR-010).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.float_type;

namespace {

using data::FloatStorage;
using data::TypeId;
using data::TypeLevel;

TEST(FloatTypeTests, UnspecifiedFloatIdentifiesAsFloat) {
    const auto type = data::make_float();
    EXPECT_EQ(type->id(), TypeId::Float);
}

TEST(FloatTypeTests, UnspecifiedFloatReportsCompare) {
    EXPECT_EQ(data::make_float()->level(), TypeLevel::Compare);
}

TEST(FloatTypeTests, UnspecifiedFloatDescribesStorageAsNone) {
    EXPECT_EQ(data::make_float()->describe(), "Float(storage: None)");
}

TEST(FloatTypeTests, StorageSpecifiedReportsAccess) {
    const auto type = data::make_float(FloatStorage::B32);
    EXPECT_EQ(type->level(), TypeLevel::Access);
    EXPECT_EQ(type->describe(), "Float(storage: 32 bits)");
}

TEST(FloatTypeTests, PredefinedFormsMatchTheSpecification) {
    EXPECT_EQ(data::floating()->describe(), "Float(storage: None)");
    EXPECT_EQ(data::float32()->describe(), "Float(storage: 32 bits)");
    EXPECT_EQ(data::float64()->describe(), "Float(storage: 64 bits)");
}

TEST(FloatTypeTests, PredefinedAccessorReturnsTheSameInstance) {
    EXPECT_EQ(data::float64().get(), data::float64().get());
}

// Compatibility (FR-010): storage-direction cases.
TEST(FloatCompatibilityTests, UnconstrainedRequirementAcceptsAnyFloat) {
    const auto required = data::make_float();
    EXPECT_TRUE(data::make_float()->is_compatible_with(*required));
    EXPECT_TRUE(data::float64()->is_compatible_with(*required));
}

TEST(FloatCompatibilityTests, SmallerProvidedStorageIsCompatible) {
    EXPECT_TRUE(data::float32()->is_compatible_with(*data::float64()));
}

TEST(FloatCompatibilityTests, EqualProvidedStorageIsCompatible) {
    EXPECT_TRUE(data::float64()->is_compatible_with(*data::float64()));
}

TEST(FloatCompatibilityTests, LargerProvidedStorageIsIncompatible) {
    EXPECT_FALSE(data::float64()->is_compatible_with(*data::float32()));
}

TEST(FloatCompatibilityTests, MissingRequiredStorageIsIncompatible) {
    EXPECT_FALSE(data::make_float()->is_compatible_with(*data::float32()));
}

}  // namespace
