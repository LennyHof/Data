// List construction, element/storage properties, predefined form (US1;
// FR-015..018, FR-023) plus recursive compatibility, storage diagnostics, and
// rejected construction (US2; FR-016, FR-017, FR-029, FR-030).

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.integer_type;
import data.string_type;
import data.list_type;

namespace {

auto shared(data::Type type) -> std::shared_ptr<const data::Type> {
    return std::make_shared<const data::Type>(std::move(type));
}

TEST(ListType, ConstructionIdentifiesList) {
    auto type = data::make_list();
    EXPECT_EQ(type.id(), data::TypeId::List);
    EXPECT_EQ(type.short_name(), "List");
    EXPECT_FALSE(type.is_category());
}

TEST(ListType, ElementAndStoragePropertiesRender) {
    auto list = data::make_list(shared(data::int32()),
                                data::Storage(data::Storage::Mode::FixedSize, 10));
    EXPECT_EQ(list.describe(),
              "List(element type: Integer(encoding: Signed, storage: 32 bits), "
              "storage: Fixed Size(10))");

    auto element_only = data::make_list(shared(data::integer()));
    EXPECT_EQ(element_only.describe(),
              "List(element type: Integer(encoding: None, storage: None), storage: None)");
}

TEST(ListType, LevelsFollowFr023) {
    EXPECT_EQ(data::make_list().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(shared(data::int32())).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(shared(data::integer()),
                              data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(shared(data::int32()),
                              data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Access);
}

TEST(ListType, PredefinedFormMatchesFr018) {
    EXPECT_EQ(data::list().describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::list().level(), data::TypeLevel::Compare);
}

TEST(ListType, StorageWithoutElementTypeIsRejectedWithExactDiagnostic) {
    // FR-017.
    EXPECT_THROW(
        {
            try {
                (void)data::make_list(nullptr,
                                      data::Storage(data::Storage::Mode::FixedSize, 10));
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "List storage is specified, but not element type");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(ListType, StorageValueDiagnosticsFollowFr029) {
    // The shared Storage validation rejects invalid values before list creation.
    EXPECT_THROW((void)data::Storage(data::Storage::Mode::FixedCapacity, 0),
                 std::invalid_argument);
    EXPECT_THROW((void)data::Storage(data::Storage::Mode::InitialCapacity),
                 std::invalid_argument);
}

TEST(ListType, RejectedConstructionLeavesNoTypeAndExistingTypesIntact) {
    // FR-030.
    const auto before = data::list().describe();
    EXPECT_THROW((void)data::make_list(nullptr,
                                       data::Storage(data::Storage::Mode::VariableSize)),
                 std::invalid_argument);
    EXPECT_EQ(data::list().describe(), before);
}

// --- Compatibility (US2; FR-016) ---

TEST(ListCompatibility, UnconstrainedRequiredAcceptsAnyList) {
    auto provided = data::make_list(shared(data::int32()),
                                    data::Storage(data::Storage::Mode::FixedSize, 10));
    EXPECT_TRUE(provided.is_compatible_with(data::list()));
}

TEST(ListCompatibility, ElementTypesCompareRecursively) {
    auto provided = data::make_list(shared(data::int32()));
    auto required_wider = data::make_list(shared(data::int64()));
    auto required_narrower = data::make_list(shared(data::int8()));

    EXPECT_TRUE(provided.is_compatible_with(required_wider));
    EXPECT_FALSE(provided.is_compatible_with(required_narrower));
}

TEST(ListCompatibility, NestedListOfListRecursion) {
    auto provided = data::make_list(shared(data::make_list(shared(data::int16()))));
    auto required = data::make_list(shared(data::make_list(shared(data::int64()))));
    auto incompatible_required =
        data::make_list(shared(data::make_list(shared(data::uint16()))));

    EXPECT_TRUE(provided.is_compatible_with(required));
    EXPECT_FALSE(provided.is_compatible_with(incompatible_required));
}

TEST(ListCompatibility, MissingProvidedElementFailsARequiredElement) {
    auto required = data::make_list(shared(data::integer()));
    EXPECT_FALSE(data::list().is_compatible_with(required));
    auto result = data::list().check_compatibility(required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type"), std::string::npos);
}

TEST(ListCompatibility, StorageMustMatchModeAndValueExactly) {
    auto provided = data::make_list(shared(data::int32()),
                                    data::Storage(data::Storage::Mode::FixedSize, 10));
    auto same = data::make_list(shared(data::int32()),
                                data::Storage(data::Storage::Mode::FixedSize, 10));
    auto other_value = data::make_list(shared(data::int32()),
                                       data::Storage(data::Storage::Mode::FixedSize, 20));
    auto other_mode = data::make_list(shared(data::int32()),
                                      data::Storage(data::Storage::Mode::FixedCapacity, 10));

    EXPECT_TRUE(provided.is_compatible_with(same));
    // Compatible elements, different storage (clarification 2026-11-04).
    EXPECT_FALSE(provided.is_compatible_with(other_value));
    EXPECT_FALSE(provided.is_compatible_with(other_mode));
}

TEST(ListCompatibility, NestedFailureReportsTheElementPosition) {
    // FR-006: the first incompatibility is reported at its nested position.
    auto provided = data::make_list(shared(data::int64()));
    auto required = data::make_list(shared(data::int32()));
    auto result = provided.check_compatibility(required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type of the provided List"), std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 32 bits)"),
              std::string::npos);
}

TEST(ListCompatibility, DifferentKindsAreIncompatible) {
    EXPECT_FALSE(data::list().is_compatible_with(data::string()));
    EXPECT_FALSE(data::string().is_compatible_with(data::list()));
}

}  // namespace
