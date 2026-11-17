// Cross-kind incompatibility, success-with-empty-details, first-incompatibility
// reporting, nested-element positions, and category-versus-concrete direction
// (FR-006..008, FR-014).

#include <gtest/gtest.h>

#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.ordering;
import data.boolean_type;
import data.integer_type;
import data.float_type;
import data.decimal_type;
import data.string_type;
import data.date_type;
import data.time_type;
import data.date_time_type;
import data.duration_type;
import data.list_type;
import data.sequence_type;
import data.set_type;
import data.map_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

namespace {

using data::Storage;

// FR-008: primitive types of different kinds are incompatible.
TEST(CompatibilityTests, DifferentPrimitiveKindsAreIncompatible) {
    EXPECT_FALSE(data::integer()->is_compatible_with(*data::floating()));
    EXPECT_FALSE(data::floating()->is_compatible_with(*data::string()));
    EXPECT_FALSE(data::string()->is_compatible_with(*data::integer()));
}

// New primitive kinds are incompatible with every other kind, both ways.
TEST(CompatibilityTests, NewPrimitiveKindsAreIncompatibleWithOtherKinds) {
    EXPECT_FALSE(data::boolean()->is_compatible_with(*data::integer()));
    EXPECT_FALSE(data::decimal()->is_compatible_with(*data::floating()));
    EXPECT_FALSE(data::floating()->is_compatible_with(*data::decimal()));
    EXPECT_FALSE(data::date()->is_compatible_with(*data::date_time()));
    EXPECT_FALSE(data::date_time()->is_compatible_with(*data::date()));
    EXPECT_FALSE(data::time_type()->is_compatible_with(*data::duration()));
    EXPECT_FALSE(data::duration()->is_compatible_with(*data::time_type()));
}

// New composite kinds are incompatible with every other kind, both ways.
TEST(CompatibilityTests, NewCompositeKindsAreIncompatibleWithOtherKinds) {
    EXPECT_FALSE(data::set()->is_compatible_with(*data::list()));
    EXPECT_FALSE(data::list()->is_compatible_with(*data::set()));
    EXPECT_FALSE(data::map()->is_compatible_with(*data::set()));
    EXPECT_FALSE(data::set()->is_compatible_with(*data::map()));
    EXPECT_FALSE(data::map()->is_compatible_with(*data::sequence()));
    EXPECT_FALSE(data::sequence()->is_compatible_with(*data::map()));
    EXPECT_FALSE(data::boolean()->is_compatible_with(*data::set()));
    EXPECT_FALSE(data::set()->is_compatible_with(*data::boolean()));
}

// New kinds never satisfy categories that exclude them.
TEST(CompatibilityTests, NewKindsRespectCategoryMembership) {
    EXPECT_FALSE(data::boolean()->is_compatible_with(*data::numeric()));
    EXPECT_FALSE(data::date()->is_compatible_with(*data::numeric()));
    EXPECT_FALSE(data::duration()->is_compatible_with(*data::collection()));
    EXPECT_FALSE(data::sequence()->is_compatible_with(*data::collection()));
    EXPECT_FALSE(data::decimal()->is_compatible_with(*data::sequenceable()));
}

// Nested composite constraints compare recursively through new kinds.
TEST(CompatibilityTests, NestedCompositeConstraintsCompareRecursively) {
    const auto required = data::make_set(data::make_list(data::integer()));
    const auto provided = data::make_set(data::make_list(data::int32()));
    EXPECT_TRUE(provided->is_compatible_with(*required));
    const auto incompatible = data::make_set(data::make_list(data::utf8_string()));
    EXPECT_FALSE(incompatible->is_compatible_with(*required));

    const auto required_map = data::make_map(data::integer(), data::make_set(data::integer()));
    const auto provided_map = data::make_map(data::int32(), data::make_set(data::int32()));
    EXPECT_TRUE(provided_map->is_compatible_with(*required_map));
    const auto incompatible_map = data::make_map(data::int32(), data::make_set(data::string()));
    EXPECT_FALSE(incompatible_map->is_compatible_with(*required_map));
}

// FR-014: composite types of different kinds are incompatible, and primitive
// versus composite is incompatible in either direction.
TEST(CompatibilityTests, DifferentCompositeKindsAreIncompatible) {
    EXPECT_FALSE(data::list()->is_compatible_with(*data::sequence()));
    EXPECT_FALSE(data::sequence()->is_compatible_with(*data::list()));
}

TEST(CompatibilityTests, PrimitiveAndCompositeAreIncompatibleBothWays) {
    EXPECT_FALSE(data::integer()->is_compatible_with(*data::list()));
    EXPECT_FALSE(data::list()->is_compatible_with(*data::integer()));
}

// FR-006: a successful detailed check reports no diagnostic details.
TEST(CompatibilityTests, SuccessReportsNoDetails) {
    const auto result = data::int32()->check_compatibility(*data::int64());
    EXPECT_TRUE(result.compatible);
    EXPECT_TRUE(result.details.empty());
}

// FR-006: is_compatible_with agrees with check_compatibility.
TEST(CompatibilityTests, BooleanAndDetailedChecksAgree) {
    const auto provided = data::int64();
    const auto required = data::int32();
    EXPECT_EQ(provided->is_compatible_with(*required),
              provided->check_compatibility(*required).compatible);
    EXPECT_EQ(data::int32()->is_compatible_with(*data::int64()),
              data::int32()->check_compatibility(*data::int64()).compatible);
}

// FR-006: a failure reports the first incompatibility found, naming both types.
TEST(CompatibilityTests, FailureNamesProvidedAndRequiredTypes) {
    const auto result = data::integer()->check_compatibility(*data::floating());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Integer(encoding: None, storage: None)"), std::string::npos);
    EXPECT_NE(result.details.find("Float(storage: None)"), std::string::npos);
}

// FR-006: the first incompatibility is reported when several exist.
TEST(CompatibilityTests, FirstIncompatibilityIsReported) {
    // Both the encoding and the storage conflict; the encoding is checked first.
    const auto provided =
        data::make_integer(data::IntegerEncoding::Unsigned, data::IntegerStorage::B64);
    const auto required =
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32);
    const auto result = provided->check_compatibility(*required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("encoding"), std::string::npos);
    EXPECT_EQ(result.details.find("larger than the required storage"), std::string::npos);
}

// FR-006: a nested element failure states the nested element position.
TEST(CompatibilityTests, NestedFailureStatesTheElementPosition) {
    const auto provided = data::make_list(data::make_list(data::int64()));
    const auto required = data::make_list(data::make_list(data::int32()));
    const auto result = provided->check_compatibility(*required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("In the element type of the provided List"), std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 64 bits)"),
              std::string::npos);
    EXPECT_NE(result.details.find("Integer(encoding: Signed, storage: 32 bits)"),
              std::string::npos);
}

// FR-007: category direction rules.
TEST(CompatibilityTests, RequiredCategoryAcceptsIncludedConcreteType) {
    EXPECT_TRUE(data::integer()->is_compatible_with(*data::numeric()));
}

TEST(CompatibilityTests, RequiredCategoryRejectsExcludedConcreteType) {
    EXPECT_FALSE(data::string()->is_compatible_with(*data::numeric()));
}

TEST(CompatibilityTests, ProvidedCategoryNeverSatisfiesConcreteRequiredType) {
    const auto result = data::numeric()->check_compatibility(*data::integer());
    EXPECT_FALSE(result.compatible);
    EXPECT_FALSE(result.details.empty());
}

// A category element constraint failure also reports the nested position.
TEST(CompatibilityTests, CategoryElementFailureStatesTheElementPosition) {
    const auto required = data::make_collection(data::int32());
    const auto provided = data::make_list(data::int64());
    const auto result = provided->check_compatibility(*required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type"), std::string::npos);
}

}  // namespace
