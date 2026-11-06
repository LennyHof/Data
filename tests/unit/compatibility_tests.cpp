// Cross-kind compatibility, detailed results, empty success details, and
// first-failure reporting (US2; FR-006..008, FR-014).

#include <gtest/gtest.h>

#include <memory>
#include <string>

import data.type;
import data.storage;
import data.integer_type;
import data.float_type;
import data.string_type;
import data.list_type;
import data.sequence_type;
import data.numeric_category;
import data.collection_category;

namespace {

auto shared(data::Type type) -> std::shared_ptr<const data::Type> {
    return std::make_shared<const data::Type>(std::move(type));
}

TEST(Compatibility, PrimitiveKindsAreMutuallyIncompatible) {
    // FR-008.
    EXPECT_FALSE(data::integer().is_compatible_with(data::string()));
    EXPECT_FALSE(data::string().is_compatible_with(data::floating()));
    EXPECT_FALSE(data::floating().is_compatible_with(data::integer()));
}

TEST(Compatibility, PrimitiveAndCompositeAreIncompatibleInBothDirections) {
    // FR-014.
    EXPECT_FALSE(data::integer().is_compatible_with(data::list()));
    EXPECT_FALSE(data::list().is_compatible_with(data::integer()));
    EXPECT_FALSE(data::string().is_compatible_with(data::sequence()));
    EXPECT_FALSE(data::sequence().is_compatible_with(data::string()));
}

TEST(Compatibility, KindMismatchDetailsNameBothKinds) {
    auto result = data::integer().check_compatibility(data::string());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Integer"), std::string::npos);
    EXPECT_NE(result.details.find("String"), std::string::npos);
}

TEST(Compatibility, SuccessReportsNoDetails) {
    // FR-006: success carries no diagnostic details.
    auto result = data::int32().check_compatibility(data::int64());
    EXPECT_TRUE(result.compatible);
    EXPECT_TRUE(result.details.empty());
}

TEST(Compatibility, FailureDetailsContainBothFr005Descriptions) {
    auto result = data::float64().check_compatibility(data::float32());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Float(storage: 64 bits)"), std::string::npos);
    EXPECT_NE(result.details.find("Float(storage: 32 bits)"), std::string::npos);
}

TEST(Compatibility, OnlyTheFirstIncompatibilityIsReported) {
    // Clarification 2026-11-04: report the first incompatibility found.
    // Both the encoding and the storage are incompatible; the encoding rule
    // is checked first.
    auto provided = data::make_integer(data::IntegerEncoding::Unsigned,
                                       data::IntegerStorage::B64);
    auto required = data::make_integer(data::IntegerEncoding::Signed,
                                       data::IntegerStorage::B32);
    auto result = provided.check_compatibility(required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("encodings do not match"), std::string::npos);
    EXPECT_EQ(result.details.find("storage is larger"), std::string::npos);
}

TEST(Compatibility, ProvidedCategoryFailsAConcreteRequiredType) {
    // FR-007.
    auto result = data::numeric().check_compatibility(data::integer());
    EXPECT_FALSE(result.compatible);
    EXPECT_FALSE(result.details.empty());
}

TEST(Compatibility, NestedFirstFailureCarriesThePositionPath) {
    // A failure two levels deep names each element position once.
    auto provided = data::make_list(shared(data::make_list(shared(data::int64()))));
    auto required = data::make_list(shared(data::make_list(shared(data::int8()))));
    auto result = provided.check_compatibility(required);
    EXPECT_FALSE(result.compatible);

    const auto first = result.details.find("element type of the provided List");
    ASSERT_NE(first, std::string::npos);
    const auto second = result.details.find("element type of the provided List", first + 1);
    EXPECT_NE(second, std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 8 bits)"),
              std::string::npos);
}

TEST(Compatibility, BooleanCheckMatchesDetailedCheck) {
    const auto pairs_compatible = data::int32().is_compatible_with(data::integer());
    EXPECT_EQ(pairs_compatible,
              data::int32().check_compatibility(data::integer()).compatible);

    const auto pairs_incompatible = data::list().is_compatible_with(data::integer());
    EXPECT_EQ(pairs_incompatible,
              data::list().check_compatibility(data::integer()).compatible);
}

TEST(Compatibility, RequiredCategoryChecksViaTheCategoryRules) {
    // FR-007: the required category decides compatibility.
    auto required = data::make_collection(shared(data::int64()));
    auto provided = data::make_list(shared(data::int16()),
                                    data::Storage(data::Storage::Mode::VariableSize));
    EXPECT_TRUE(provided.is_compatible_with(required));
}

}  // namespace
