// String construction, properties, level, description, predefined forms
// (FR-011, FR-013, FR-022), the FR-012 rejection, FR-029 storage diagnostics,
// and FR-030 no-partial-type behavior.

#include <gtest/gtest.h>

#include <optional>
#include <stdexcept>
#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.string_type;

namespace {

using data::Storage;
using data::StringEncoding;
using data::TypeId;
using data::TypeLevel;

TEST(StringTypeTests, UnspecifiedStringIdentifiesAsString) {
    EXPECT_EQ(data::make_string()->id(), TypeId::String);
}

TEST(StringTypeTests, UnspecifiedStringReportsCompare) {
    EXPECT_EQ(data::make_string()->level(), TypeLevel::Compare);
}

TEST(StringTypeTests, UnspecifiedStringDescribesPropertiesAsNone) {
    EXPECT_EQ(data::make_string()->describe(), "String(encoding: None, storage: None)");
}

TEST(StringTypeTests, FullySpecifiedStringReportsAccess) {
    const auto type =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedSize, 10));
    EXPECT_EQ(type->level(), TypeLevel::Access);
    EXPECT_EQ(type->describe(), "String(encoding: Byte, storage: Fixed Size(10))");
}

TEST(StringTypeTests, EncodingOnlyReportsCompare) {
    EXPECT_EQ(data::make_string(StringEncoding::Utf8)->level(), TypeLevel::Compare);
}

TEST(StringTypeTests, StorageModesRender) {
    EXPECT_EQ(data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 20))
                  ->describe(),
              "String(encoding: Byte, storage: Fixed Capacity(20))");
    EXPECT_EQ(data::make_string(StringEncoding::Byte, Storage(Storage::Mode::InitialCapacity, 5))
                  ->describe(),
              "String(encoding: Byte, storage: Initial Capacity(5))");
    EXPECT_EQ(
        data::make_string(StringEncoding::Utf8, Storage(Storage::Mode::VariableSize))->describe(),
        "String(encoding: UTF-8, storage: Variable Size)");
}

TEST(StringTypeTests, PredefinedFormsMatchTheSpecification) {
    EXPECT_EQ(data::string()->describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::byte_string()->describe(), "String(encoding: Byte, storage: Variable Size)");
    EXPECT_EQ(data::utf8_string()->describe(), "String(encoding: UTF-8, storage: Variable Size)");
}

// FR-012: a fixed-size UTF-8 string is rejected with the exact diagnostic.
TEST(StringTypeTests, FixedSizeUtf8StringIsRejected) {
    EXPECT_THROW(
        {
            try {
                auto type =
                    data::make_string(StringEncoding::Utf8, Storage(Storage::Mode::FixedSize, 10));
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Fixed-sized storage is unavailable for UTF-8 strings");
                throw;
            }
        },
        std::invalid_argument);
}

// FR-029: storage value diagnostics.
TEST(StorageTests, ZeroValueIsRejected) {
    EXPECT_THROW(
        {
            try {
                Storage storage(Storage::Mode::FixedSize, 0);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Storage size or capacity must be greater than zero");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageTests, FixedSizeWithoutValueIsRejected) {
    EXPECT_THROW(
        {
            try {
                Storage storage(Storage::Mode::FixedSize);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Fixed Size storage is specified, but not its size");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageTests, FixedCapacityWithoutValueIsRejected) {
    EXPECT_THROW(
        {
            try {
                Storage storage(Storage::Mode::FixedCapacity);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Fixed Capacity storage is specified, but not its capacity");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageTests, InitialCapacityWithoutValueIsRejected) {
    EXPECT_THROW(
        {
            try {
                Storage storage(Storage::Mode::InitialCapacity);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Initial Capacity storage is specified, but not its capacity");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageTests, VariableSizeWithValueIsRejected) {
    EXPECT_THROW(
        {
            try {
                Storage storage(Storage::Mode::VariableSize, 10);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Variable Size storage does not accept a size or capacity value");
                throw;
            }
        },
        std::invalid_argument);
}

// FR-030: a rejected definition produces no type and existing types are unchanged.
TEST(StringTypeTests, RejectedDefinitionLeavesExistingTypesUnchanged) {
    const auto existing = data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedSize, 10));
    const auto description_before = existing->describe();
    EXPECT_THROW(auto t = data::make_string(StringEncoding::Utf8,
                                            Storage(Storage::Mode::FixedSize, 10)),
                 std::invalid_argument);
    EXPECT_EQ(existing->describe(), description_before);
    EXPECT_EQ(existing->level(), TypeLevel::Access);
}

// Compatibility (FR-011): required properties must be present and match.
TEST(StringCompatibilityTests, UnconstrainedRequirementAcceptsAnyString) {
    EXPECT_TRUE(data::utf8_string()->is_compatible_with(*data::string()));
}

TEST(StringCompatibilityTests, MatchingEncodingAndStorageAreCompatible) {
    EXPECT_TRUE(data::byte_string()->is_compatible_with(*data::byte_string()));
}

TEST(StringCompatibilityTests, DifferentEncodingsAreIncompatible) {
    EXPECT_FALSE(data::byte_string()->is_compatible_with(*data::utf8_string()));
}

TEST(StringCompatibilityTests, MissingRequiredEncodingIsIncompatible) {
    const auto provided = data::make_string();
    const auto required = data::make_string(StringEncoding::Byte);
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(StringCompatibilityTests, ProvidedWithExtraPropertiesIsCompatible) {
    const auto provided =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedSize, 10));
    const auto required = data::make_string(StringEncoding::Byte);
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(StringCompatibilityTests, SameModeAndValueAreCompatible) {
    const auto provided =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 10));
    const auto required =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 10));
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(StringCompatibilityTests, SameModeDifferentValueIsIncompatible) {
    const auto provided =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 10));
    const auto required =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 20));
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(StringCompatibilityTests, DifferentModesAreIncompatible) {
    const auto provided =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedSize, 10));
    const auto required =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::FixedCapacity, 10));
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(StringCompatibilityTests, MissingRequiredStorageIsIncompatible) {
    const auto provided = data::make_string(StringEncoding::Byte);
    const auto required =
        data::make_string(StringEncoding::Byte, Storage(Storage::Mode::VariableSize));
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

}  // namespace
