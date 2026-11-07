// Integer construction, properties, level, description, predefined forms
// (FR-009, FR-013, FR-022), and compatibility direction cases (FR-009).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.integer_type;

namespace {

using data::IntegerEncoding;
using data::IntegerStorage;
using data::TypeId;
using data::TypeLevel;

TEST(IntegerTypeTests, UnspecifiedIntegerIdentifiesAsInteger) {
    const auto type = data::make_integer();
    EXPECT_EQ(type->id(), TypeId::Integer);
}

TEST(IntegerTypeTests, UnspecifiedIntegerReportsCompare) {
    const auto type = data::make_integer();
    EXPECT_EQ(type->level(), TypeLevel::Compare);
}

TEST(IntegerTypeTests, UnspecifiedIntegerDescribesPropertiesAsNone) {
    const auto type = data::make_integer();
    EXPECT_EQ(type->describe(), "Integer(encoding: None, storage: None)");
}

TEST(IntegerTypeTests, EncodingOnlyReportsCompare) {
    const auto type = data::make_integer(IntegerEncoding::Signed);
    EXPECT_EQ(type->level(), TypeLevel::Compare);
    EXPECT_EQ(type->describe(), "Integer(encoding: Signed, storage: None)");
}

TEST(IntegerTypeTests, StorageOnlyReportsCompare) {
    const auto type = data::make_integer({}, IntegerStorage::B16);
    EXPECT_EQ(type->level(), TypeLevel::Compare);
    EXPECT_EQ(type->describe(), "Integer(encoding: None, storage: 16 bits)");
}

TEST(IntegerTypeTests, FullySpecifiedIntegerReportsAccess) {
    const auto type = data::make_integer(IntegerEncoding::Signed, IntegerStorage::B32);
    EXPECT_EQ(type->level(), TypeLevel::Access);
    EXPECT_EQ(type->describe(), "Integer(encoding: Signed, storage: 32 bits)");
}

TEST(IntegerTypeTests, UnsignedEncodingDescribes) {
    const auto type = data::make_integer(IntegerEncoding::Unsigned, IntegerStorage::B64);
    EXPECT_EQ(type->describe(), "Integer(encoding: Unsigned, storage: 64 bits)");
}

TEST(IntegerTypeTests, PredefinedFormsMatchTheSpecification) {
    EXPECT_EQ(data::integer()->describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::int8()->describe(), "Integer(encoding: Signed, storage: 8 bits)");
    EXPECT_EQ(data::int16()->describe(), "Integer(encoding: Signed, storage: 16 bits)");
    EXPECT_EQ(data::int32()->describe(), "Integer(encoding: Signed, storage: 32 bits)");
    EXPECT_EQ(data::int64()->describe(), "Integer(encoding: Signed, storage: 64 bits)");
    EXPECT_EQ(data::uint8()->describe(), "Integer(encoding: Unsigned, storage: 8 bits)");
    EXPECT_EQ(data::uint16()->describe(), "Integer(encoding: Unsigned, storage: 16 bits)");
    EXPECT_EQ(data::uint32()->describe(), "Integer(encoding: Unsigned, storage: 32 bits)");
    EXPECT_EQ(data::uint64()->describe(), "Integer(encoding: Unsigned, storage: 64 bits)");
}

TEST(IntegerTypeTests, PredefinedAccessorReturnsTheSameInstance) {
    EXPECT_EQ(data::int32().get(), data::int32().get());
}

// Compatibility (FR-009): unconstrained requirement accepts any integer.
TEST(IntegerCompatibilityTests, UnconstrainedRequirementAcceptsAnyInteger) {
    const auto required = data::make_integer();
    EXPECT_TRUE(data::make_integer()->is_compatible_with(*required));
    EXPECT_TRUE(data::int32()->is_compatible_with(*required));
}

TEST(IntegerCompatibilityTests, MatchingEncodingsAreCompatible) {
    const auto provided = data::make_integer(IntegerEncoding::Signed);
    const auto required = data::make_integer(IntegerEncoding::Signed);
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(IntegerCompatibilityTests, DifferentEncodingsAreIncompatible) {
    const auto provided = data::make_integer(IntegerEncoding::Unsigned);
    const auto required = data::make_integer(IntegerEncoding::Signed);
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(IntegerCompatibilityTests, MissingRequiredEncodingIsIncompatible) {
    const auto provided = data::make_integer();
    const auto required = data::make_integer(IntegerEncoding::Signed);
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(IntegerCompatibilityTests, SmallerProvidedStorageIsCompatible) {
    EXPECT_TRUE(data::int32()->is_compatible_with(*data::int64()));
}

TEST(IntegerCompatibilityTests, EqualProvidedStorageIsCompatible) {
    EXPECT_TRUE(data::int32()->is_compatible_with(*data::int32()));
}

TEST(IntegerCompatibilityTests, LargerProvidedStorageIsIncompatible) {
    EXPECT_FALSE(data::int64()->is_compatible_with(*data::int32()));
}

TEST(IntegerCompatibilityTests, MissingRequiredStorageIsIncompatible) {
    const auto provided = data::make_integer(IntegerEncoding::Signed);
    EXPECT_FALSE(provided->is_compatible_with(*data::int32()));
}

TEST(IntegerCompatibilityTests, LargerStorageFailureNamesBothTypesAndStorage) {
    const auto result = data::int64()->check_compatibility(*data::int32());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 32 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("storage"), std::string::npos);
}

}  // namespace
