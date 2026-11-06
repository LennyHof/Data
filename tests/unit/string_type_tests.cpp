// String construction, storage modes, encodings, predefined forms (US1;
// FR-011..013, FR-022) plus storage diagnostics and rejected construction
// (US2; FR-012, FR-029, FR-030).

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

TEST(StringType, ConstructionIdentifiesString) {
    auto type = data::make_string();
    EXPECT_EQ(type.id(), data::TypeId::String);
    EXPECT_EQ(type.short_name(), "String");
    EXPECT_FALSE(type.is_category());
}

TEST(StringType, StorageModesRenderWithValues) {
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte,
                                data::Storage(data::Storage::Mode::FixedSize, 10))
                  .describe(),
              "String(encoding: Byte, storage: Fixed Size(10))");
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte,
                                data::Storage(data::Storage::Mode::FixedCapacity, 16))
                  .describe(),
              "String(encoding: Byte, storage: Fixed Capacity(16))");
    EXPECT_EQ(data::make_string(data::StringEncoding::Utf8,
                                data::Storage(data::Storage::Mode::InitialCapacity, 8))
                  .describe(),
              "String(encoding: UTF-8, storage: Initial Capacity(8))");
    EXPECT_EQ(data::make_string(data::StringEncoding::Utf8,
                                data::Storage(data::Storage::Mode::VariableSize))
                  .describe(),
              "String(encoding: UTF-8, storage: Variable Size)");
}

TEST(StringType, LevelsFollowFr022) {
    EXPECT_EQ(data::make_string().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(std::nullopt,
                                data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte,
                                data::Storage(data::Storage::Mode::FixedSize, 4))
                  .level(),
              data::TypeLevel::Access);
}

TEST(StringType, PredefinedFormsMatchFr013) {
    EXPECT_EQ(data::string().describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::byte_string().describe(), "String(encoding: Byte, storage: Variable Size)");
    EXPECT_EQ(data::utf8_string().describe(),
              "String(encoding: UTF-8, storage: Variable Size)");
}

TEST(StringType, Utf8WithFixedSizeIsRejectedWithExactDiagnostic) {
    // FR-012.
    EXPECT_THROW(
        {
            try {
                (void)data::make_string(data::StringEncoding::Utf8,
                                        data::Storage(data::Storage::Mode::FixedSize, 10));
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Fixed-sized storage is unavailable for UTF-8 strings");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StringType, ByteWithFixedSizeIsAccepted) {
    EXPECT_NO_THROW((void)data::make_string(
        data::StringEncoding::Byte, data::Storage(data::Storage::Mode::FixedSize, 10)));
}

// --- Storage value diagnostics (FR-029) ---

TEST(StorageValidation, ZeroCountIsRejected) {
    EXPECT_THROW(
        {
            try {
                (void)data::Storage(data::Storage::Mode::FixedSize, 0);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Storage size or capacity must be greater than zero");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageValidation, SizedModesRequireAValue) {
    EXPECT_THROW(
        {
            try {
                (void)data::Storage(data::Storage::Mode::FixedSize);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(), "Fixed Size storage is specified, but not its size");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                (void)data::Storage(data::Storage::Mode::FixedCapacity);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Fixed Capacity storage is specified, but not its capacity");
                throw;
            }
        },
        std::invalid_argument);
    EXPECT_THROW(
        {
            try {
                (void)data::Storage(data::Storage::Mode::InitialCapacity);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Initial Capacity storage is specified, but not its capacity");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StorageValidation, VariableSizeForbidsAValue) {
    EXPECT_THROW(
        {
            try {
                (void)data::Storage(data::Storage::Mode::VariableSize, 5);
            } catch (const std::invalid_argument& error) {
                EXPECT_STREQ(error.what(),
                             "Variable Size storage does not accept a size or capacity value");
                throw;
            }
        },
        std::invalid_argument);
}

TEST(StringType, RejectedConstructionLeavesNoTypeAndExistingTypesIntact) {
    // FR-030: a rejected definition produces no type and has no side effects.
    const auto before = data::utf8_string().describe();
    EXPECT_THROW((void)data::make_string(data::StringEncoding::Utf8,
                                         data::Storage(data::Storage::Mode::FixedSize, 3)),
                 std::invalid_argument);
    EXPECT_EQ(data::utf8_string().describe(), before);
}

// --- Compatibility (US2; FR-011) ---

TEST(StringCompatibility, RequiredPropertiesMustBePresent) {
    // The required encoding must be present in the provided type.
    EXPECT_FALSE(data::string().is_compatible_with(data::byte_string()));
    auto no_encoding =
        data::make_string(std::nullopt, data::Storage(data::Storage::Mode::VariableSize));
    EXPECT_FALSE(no_encoding.is_compatible_with(data::byte_string()));
    EXPECT_TRUE(data::byte_string().is_compatible_with(data::string()));
}

TEST(StringCompatibility, EncodingsMustMatch) {
    EXPECT_FALSE(data::byte_string().is_compatible_with(data::utf8_string()));
    EXPECT_TRUE(data::utf8_string().is_compatible_with(data::utf8_string()));
}

TEST(StringCompatibility, StorageMustMatchModeAndValueExactly) {
    auto fixed10 = data::make_string(data::StringEncoding::Byte,
                                     data::Storage(data::Storage::Mode::FixedSize, 10));
    auto fixed20 = data::make_string(data::StringEncoding::Byte,
                                     data::Storage(data::Storage::Mode::FixedSize, 20));
    auto capacity10 = data::make_string(data::StringEncoding::Byte,
                                        data::Storage(data::Storage::Mode::FixedCapacity, 10));

    EXPECT_TRUE(fixed10.is_compatible_with(fixed10));
    // Same mode, different value (clarification 2026-11-04).
    EXPECT_FALSE(fixed10.is_compatible_with(fixed20));
    // Different mode, same value.
    EXPECT_FALSE(fixed10.is_compatible_with(capacity10));

    auto result = fixed10.check_compatibility(fixed20);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Fixed Size(10)"), std::string::npos);
    EXPECT_NE(result.details.find("Fixed Size(20)"), std::string::npos);
}

TEST(StringCompatibility, MissingProvidedStorageFailsARequiredStorage) {
    auto required = data::make_string(std::nullopt,
                                      data::Storage(data::Storage::Mode::VariableSize));
    EXPECT_FALSE(data::string().is_compatible_with(required));
}

}  // namespace
