// Category construction, membership, predefined forms (US1; FR-024..028) and
// category compatibility: membership, subsets, element constraints (US2;
// FR-007, FR-025..027).

#include <gtest/gtest.h>

#include <memory>
#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.integer_type;
import data.float_type;
import data.string_type;
import data.list_type;
import data.sequence_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

namespace {

auto shared(data::Type type) -> std::shared_ptr<const data::Type> {
    return std::make_shared<const data::Type>(std::move(type));
}

TEST(Categories, ConstructionIdentifiesEachCategory) {
    EXPECT_EQ(data::make_numeric().id(), data::TypeId::Numeric);
    EXPECT_TRUE(data::make_numeric().is_category());
    EXPECT_EQ(data::make_collection().id(), data::TypeId::Collection);
    EXPECT_TRUE(data::make_collection().is_category());
    EXPECT_EQ(data::make_sequenceable().id(), data::TypeId::Sequenceable);
    EXPECT_TRUE(data::make_sequenceable().is_category());
}

TEST(Categories, PredefinedFormsAreUnconstrained) {
    EXPECT_EQ(data::numeric().describe(), "Numeric");
    EXPECT_EQ(data::collection().describe(), "Collection(element type: None)");
    EXPECT_EQ(data::sequenceable().describe(), "Sequenceable(element type: None)");
}

TEST(Categories, EveryCategoryReportsCompare) {
    // FR-028.
    EXPECT_EQ(data::numeric().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::collection().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::sequenceable().level(), data::TypeLevel::Compare);
}

TEST(Categories, MembershipDefinesCompatibilityWithConcreteTypes) {
    // FR-024: Numeric contains Integer and Float.
    EXPECT_TRUE(data::integer().is_compatible_with(data::numeric()));
    EXPECT_TRUE(data::floating().is_compatible_with(data::numeric()));
    EXPECT_FALSE(data::string().is_compatible_with(data::numeric()));

    // FR-025: Collection contains List.
    EXPECT_TRUE(data::list().is_compatible_with(data::collection()));
    EXPECT_FALSE(data::sequence().is_compatible_with(data::collection()));
    EXPECT_FALSE(data::integer().is_compatible_with(data::collection()));

    // FR-026: Sequenceable contains List and Sequence.
    EXPECT_TRUE(data::list().is_compatible_with(data::sequenceable()));
    EXPECT_TRUE(data::sequence().is_compatible_with(data::sequenceable()));
    EXPECT_FALSE(data::string().is_compatible_with(data::sequenceable()));
}

TEST(Categories, ProvidedCategoryNeverSatisfiesAConcreteRequiredType) {
    // FR-007.
    EXPECT_FALSE(data::numeric().is_compatible_with(data::integer()));
    auto result = data::numeric().check_compatibility(data::integer());
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("Numeric"), std::string::npos);
}

TEST(Categories, CategorySubsetRulesFollowFr027) {
    // Numeric vs Numeric: equal member sets.
    EXPECT_TRUE(data::numeric().is_compatible_with(data::numeric()));
    // Collection {List} is a subset of Sequenceable {List, Sequence}.
    EXPECT_TRUE(data::collection().is_compatible_with(data::sequenceable()));
    // The reverse is not a subset.
    EXPECT_FALSE(data::sequenceable().is_compatible_with(data::collection()));
    // Disjoint member sets.
    EXPECT_FALSE(data::numeric().is_compatible_with(data::collection()));
    EXPECT_FALSE(data::collection().is_compatible_with(data::numeric()));
}

TEST(Categories, RequiredElementConstraintAppliesToConcreteTypes) {
    // Clarification 2026-11-04: a provided type without an element type is
    // incompatible with a required element constraint.
    auto required_collection = data::make_collection(shared(data::integer()));
    EXPECT_FALSE(data::list().is_compatible_with(required_collection));

    auto provided_list = data::make_list(shared(data::int32()));
    EXPECT_TRUE(provided_list.is_compatible_with(required_collection));

    auto provided_string_list = data::make_list(shared(data::string()));
    EXPECT_FALSE(provided_string_list.is_compatible_with(required_collection));
}

TEST(Categories, RequiredSequenceableElementConstraintCoversListAndSequence) {
    auto required = data::make_sequenceable(shared(data::integer()));

    EXPECT_TRUE(data::make_list(shared(data::int16())).is_compatible_with(required));
    EXPECT_TRUE(data::make_sequence(shared(data::uint8())).is_compatible_with(required));
    EXPECT_FALSE(data::sequence().is_compatible_with(required));
    EXPECT_FALSE(
        data::make_sequence(shared(data::floating())).is_compatible_with(required));
}

TEST(Categories, CategoryVsCategoryElementConstraints) {
    auto required = data::make_sequenceable(shared(data::integer()));

    // A provided category without an element type is incompatible.
    EXPECT_FALSE(data::collection().is_compatible_with(required));

    // A provided category with a compatible element type is compatible.
    auto provided_collection = data::make_collection(shared(data::int32()));
    EXPECT_TRUE(provided_collection.is_compatible_with(required));

    // A provided category with an incompatible element type fails.
    auto provided_float_collection = data::make_collection(shared(data::floating()));
    EXPECT_FALSE(provided_float_collection.is_compatible_with(required));

    // An unconstrained required category ignores provided constraints.
    EXPECT_TRUE(provided_collection.is_compatible_with(data::sequenceable()));
}

TEST(Categories, CategoryElementConstraintsRecurseThroughTypeRules) {
    // The element comparison applies full type rules, including categories.
    auto required = data::make_collection(shared(data::numeric()));
    auto provided_int_list = data::make_list(shared(data::int64()));
    auto provided_string_list = data::make_list(shared(data::string()));

    EXPECT_TRUE(provided_int_list.is_compatible_with(required));
    EXPECT_FALSE(provided_string_list.is_compatible_with(required));
}

TEST(Categories, ElementConstraintFailureReportsThePosition) {
    auto required = data::make_collection(shared(data::integer()));
    auto provided = data::make_list(shared(data::string()));
    auto result = provided.check_compatibility(required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type of the provided List"), std::string::npos);
    EXPECT_NE(result.details.find("Collection"), std::string::npos);
}

}  // namespace
