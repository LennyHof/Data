// Float construction, boundaries, predefined forms (US1; FR-010, FR-013,
// FR-022) and Float storage-direction compatibility (US2; FR-010).

#include <gtest/gtest.h>

#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.float_type;

namespace {

TEST(FloatType, ConstructionIdentifiesFloat) {
    auto type = data::make_float();
    EXPECT_EQ(type.id(), data::TypeId::Float);
    EXPECT_EQ(type.short_name(), "Float");
    EXPECT_FALSE(type.is_category());
}

TEST(FloatType, PropertyBoundariesCoverBothWidths) {
    EXPECT_EQ(data::make_float(data::FloatStorage::B32).describe(), "Float(storage: 32 bits)");
    EXPECT_EQ(data::make_float(data::FloatStorage::B64).describe(), "Float(storage: 64 bits)");
    EXPECT_EQ(data::make_float().describe(), "Float(storage: None)");
}

TEST(FloatType, LevelsFollowFr022) {
    EXPECT_EQ(data::make_float().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_float(data::FloatStorage::B32).level(), data::TypeLevel::Access);
}

TEST(FloatType, PredefinedFormsMatchFr013) {
    EXPECT_EQ(data::floating().describe(), "Float(storage: None)");
    EXPECT_EQ(data::float32().describe(), "Float(storage: 32 bits)");
    EXPECT_EQ(data::float64().describe(), "Float(storage: 64 bits)");
    EXPECT_EQ(data::floating().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::float32().level(), data::TypeLevel::Access);
}

// --- Compatibility (US2) ---

TEST(FloatCompatibility, UnconstrainedRequiredAcceptsAnyFloat) {
    EXPECT_TRUE(data::float64().is_compatible_with(data::floating()));
    EXPECT_TRUE(data::floating().is_compatible_with(data::floating()));
}

TEST(FloatCompatibility, StorageDirectionIsProvidedNoLargerThanRequired) {
    // FR-010: provided storage must be no larger than required storage.
    EXPECT_TRUE(data::float32().is_compatible_with(data::float64()));
    EXPECT_TRUE(data::float64().is_compatible_with(data::float64()));
    EXPECT_FALSE(data::float64().is_compatible_with(data::float32()));
}

TEST(FloatCompatibility, MissingProvidedStorageFailsARequiredStorage) {
    EXPECT_FALSE(data::floating().is_compatible_with(data::float32()));
    auto result = data::floating().check_compatibility(data::float32());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Float(storage: None)"), std::string::npos);
    EXPECT_NE(result.details.find("Float(storage: 32 bits)"), std::string::npos);
}

TEST(FloatCompatibility, SuccessHasNoDetails) {
    auto result = data::float32().check_compatibility(data::floating());
    EXPECT_TRUE(result.compatible);
    EXPECT_TRUE(result.details.empty());
}

}  // namespace
