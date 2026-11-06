// Integer construction, boundaries, predefined forms (US1; FR-009, FR-013,
// FR-022) and Integer compatibility cases (US2; FR-009).

#include <gtest/gtest.h>

#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.integer_type;

namespace {

TEST(IntegerType, ConstructionIdentifiesInteger) {
    auto type = data::make_integer();
    EXPECT_EQ(type.id(), data::TypeId::Integer);
    EXPECT_EQ(type.short_name(), "Integer");
    EXPECT_FALSE(type.is_category());
}

TEST(IntegerType, PropertyBoundariesCoverAllEncodingsAndWidths) {
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B8)
                  .describe(),
              "Integer(encoding: Signed, storage: 8 bits)");
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B16)
                  .describe(),
              "Integer(encoding: Signed, storage: 16 bits)");
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Unsigned, data::IntegerStorage::B32)
                  .describe(),
              "Integer(encoding: Unsigned, storage: 32 bits)");
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Unsigned, data::IntegerStorage::B64)
                  .describe(),
              "Integer(encoding: Unsigned, storage: 64 bits)");
}

TEST(IntegerType, LevelsFollowFr022) {
    EXPECT_EQ(data::make_integer().level(), data::TypeLevel::Compare);
    EXPECT_EQ(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32).level(),
        data::TypeLevel::Access);
}

TEST(IntegerType, PredefinedFormsMatchFr013) {
    EXPECT_EQ(data::integer().describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::int8().describe(), "Integer(encoding: Signed, storage: 8 bits)");
    EXPECT_EQ(data::int16().describe(), "Integer(encoding: Signed, storage: 16 bits)");
    EXPECT_EQ(data::int32().describe(), "Integer(encoding: Signed, storage: 32 bits)");
    EXPECT_EQ(data::int64().describe(), "Integer(encoding: Signed, storage: 64 bits)");
    EXPECT_EQ(data::uint8().describe(), "Integer(encoding: Unsigned, storage: 8 bits)");
    EXPECT_EQ(data::uint16().describe(), "Integer(encoding: Unsigned, storage: 16 bits)");
    EXPECT_EQ(data::uint32().describe(), "Integer(encoding: Unsigned, storage: 32 bits)");
    EXPECT_EQ(data::uint64().describe(), "Integer(encoding: Unsigned, storage: 64 bits)");
}

// --- Compatibility (US2) ---

TEST(IntegerCompatibility, UnconstrainedRequiredAcceptsAnyInteger) {
    EXPECT_TRUE(data::int64().is_compatible_with(data::integer()));
    EXPECT_TRUE(data::integer().is_compatible_with(data::integer()));
}

TEST(IntegerCompatibility, ProvidedWidthMayBeSmallerOrEqual) {
    // FR-009: provided storage must be no larger than required storage.
    EXPECT_TRUE(data::int32().is_compatible_with(data::int64()));
    EXPECT_TRUE(data::int32().is_compatible_with(data::int32()));
    EXPECT_FALSE(data::int64().is_compatible_with(data::int32()));
}

TEST(IntegerCompatibility, LargerProvidedWidthReportsBothTypesAndStorage) {
    auto result = data::int64().check_compatibility(data::int32());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 32 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("storage"), std::string::npos);
}

TEST(IntegerCompatibility, EncodingsMustMatch) {
    EXPECT_FALSE(data::uint32().is_compatible_with(data::int32()));
    auto result = data::uint32().check_compatibility(data::int32());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("encodings do not match"), std::string::npos);
}

TEST(IntegerCompatibility, RequiredPropertiesMustBePresentInProvided) {
    // A required property must exist in the provided type (FR-009).
    auto unsized = data::make_integer(data::IntegerEncoding::Signed);
    EXPECT_FALSE(unsized.is_compatible_with(data::int32()));

    auto unencoded = data::make_integer(std::nullopt, data::IntegerStorage::B16);
    EXPECT_FALSE(unencoded.is_compatible_with(data::int32()));

    // The reverse holds: extra provided properties satisfy a weaker requirement.
    EXPECT_TRUE(data::int32().is_compatible_with(unsized));
}

TEST(IntegerCompatibility, BooleanAndDetailedChecksAgree) {
    auto compatible = data::int16().check_compatibility(data::int64());
    EXPECT_TRUE(compatible.compatible);
    EXPECT_TRUE(compatible.details.empty());
    EXPECT_EQ(data::int16().is_compatible_with(data::int64()), compatible.compatible);
}

}  // namespace
