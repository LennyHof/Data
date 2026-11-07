// List construction, properties, level, recursive description, predefined form
// (FR-015, FR-018, FR-023), FR-017 rejection, FR-029 diagnostics through List
// storage, FR-030 no-partial-type behavior, and recursive element and
// storage-match compatibility (FR-016).

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.integer_type;
import data.list_type;

namespace {

using data::IntegerEncoding;
using data::IntegerStorage;
using data::Storage;
using data::TypeId;
using data::TypeLevel;

TEST(ListTypeTests, UnspecifiedListIdentifiesAsList) {
    EXPECT_EQ(data::make_list()->id(), TypeId::List);
}

TEST(ListTypeTests, UnspecifiedListReportsCompare) {
    EXPECT_EQ(data::make_list()->level(), TypeLevel::Compare);
}

TEST(ListTypeTests, UnspecifiedListDescribesPropertiesAsNone) {
    EXPECT_EQ(data::make_list()->describe(), "List(element type: None, storage: None)");
}

TEST(ListTypeTests, RecursiveDescriptionRendersTheNestedElementType) {
    const auto type = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    EXPECT_EQ(type->describe(),
              "List(element type: Integer(encoding: Signed, storage: 32 bits), "
              "storage: Fixed Size(10))");
}

TEST(ListTypeTests, StorageAndAccessElementReportAccess) {
    const auto type = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    EXPECT_EQ(type->level(), TypeLevel::Access);
}

TEST(ListTypeTests, CompareElementKeepsListAtCompare) {
    const auto type =
        data::make_list(data::integer(), Storage(Storage::Mode::VariableSize));
    EXPECT_EQ(type->level(), TypeLevel::Compare);
}

TEST(ListTypeTests, ElementWithoutStorageKeepsListAtCompare) {
    EXPECT_EQ(data::make_list(data::int32())->level(), TypeLevel::Compare);
}

TEST(ListTypeTests, PredefinedFormMatchesTheSpecification) {
    EXPECT_EQ(data::list()->describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::list().get(), data::list().get());
}

// FR-017: storage without an element type is rejected with the exact diagnostic.
TEST(ListTypeTests, StorageWithoutElementTypeIsRejected) {
    EXPECT_THROW(
        {
            try {
                auto type = data::make_list(nullptr, Storage(Storage::Mode::FixedSize, 10));
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "List storage is specified, but not element type");
                throw;
            }
        },
        std::invalid_argument);
}

// FR-029: the storage diagnostics also guard List storage definitions.
TEST(ListTypeTests, ZeroStorageValueIsRejected) {
    EXPECT_THROW(auto t = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 0)),
                 std::invalid_argument);
}

// FR-030: a rejected definition produces no type and existing types are unchanged.
TEST(ListTypeTests, RejectedDefinitionLeavesExistingTypesUnchanged) {
    const auto existing = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    const auto description_before = existing->describe();
    EXPECT_THROW(auto t = data::make_list(nullptr, Storage(Storage::Mode::FixedSize, 10)),
                 std::invalid_argument);
    EXPECT_EQ(existing->describe(), description_before);
    EXPECT_EQ(existing->level(), TypeLevel::Access);
}

// Compatibility (FR-016): recursive element checks and exact storage match.
TEST(ListCompatibilityTests, UnconstrainedRequirementAcceptsAnyList) {
    const auto provided = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    EXPECT_TRUE(provided->is_compatible_with(*data::list()));
}

TEST(ListCompatibilityTests, CompatibleElementTypesAreCompatible) {
    const auto provided = data::make_list(data::int32());
    const auto required = data::make_list(data::int64());
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, IncompatibleElementTypesAreIncompatible) {
    const auto provided = data::make_list(data::int64());
    const auto required = data::make_list(data::int32());
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, MissingProvidedElementTypeIsIncompatible) {
    const auto required = data::make_list(data::int32());
    EXPECT_FALSE(data::make_list()->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, SameStorageModeAndValueAreCompatible) {
    const auto provided = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    const auto required = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, DifferentStorageModesAreIncompatible) {
    const auto provided = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    const auto required =
        data::make_list(data::int32(), Storage(Storage::Mode::FixedCapacity, 10));
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, DifferentStorageValuesAreIncompatible) {
    const auto provided = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    const auto required = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 20));
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(ListCompatibilityTests, NestedListOfListComparesRecursively) {
    const auto provided = data::make_list(data::make_list(data::int32()));
    const auto compatible_required = data::make_list(data::make_list(data::int64()));
    const auto incompatible_required = data::make_list(data::make_list(data::int8()));
    EXPECT_TRUE(provided->is_compatible_with(*compatible_required));
    EXPECT_FALSE(provided->is_compatible_with(*incompatible_required));
}

TEST(ListCompatibilityTests, NestedElementFailureReportsTheElementPosition) {
    const auto provided = data::make_list(data::int64());
    const auto required = data::make_list(data::int32());
    const auto result = provided->check_compatibility(*required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type"), std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 32 bits)"),
              std::string::npos);
}

}  // namespace
