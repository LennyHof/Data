// Category construction, membership, element constraints, Compare level, and
// unconstrained predefined forms (FR-024..028), plus category compatibility
// cases (FR-007, FR-025..027).

#include <gtest/gtest.h>

#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.storage;
import data.ordering;
import data.integer_type;
import data.float_type;
import data.decimal_type;
import data.string_type;
import data.list_type;
import data.sequence_type;
import data.set_type;
import data.map_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

namespace {

using data::Storage;
using data::TypeId;
using data::TypeLevel;

TEST(CategoryTests, CategoriesIdentifyThemselves) {
    EXPECT_EQ(data::make_numeric()->id(), TypeId::Numeric);
    EXPECT_EQ(data::make_collection()->id(), TypeId::Collection);
    EXPECT_EQ(data::make_sequenceable()->id(), TypeId::Sequenceable);
}

TEST(CategoryTests, EveryCategoryReportsCompare) {
    EXPECT_EQ(data::make_numeric()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_collection()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_sequenceable()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_collection(data::int32())->level(), TypeLevel::Compare);
}

TEST(CategoryTests, NumericRendersAsItsTypeIdNameAlone) {
    EXPECT_EQ(data::make_numeric()->describe(), "Numeric");
}

TEST(CategoryTests, ConstrainedCategoriesRenderTheirElementType) {
    EXPECT_EQ(data::make_collection()->describe(), "Collection(element type: None)");
    EXPECT_EQ(data::make_collection(data::int32())->describe(),
              "Collection(element type: Integer(encoding: Signed, storage: 32 bits))");
    EXPECT_EQ(data::make_sequenceable()->describe(), "Sequenceable(element type: None)");
}

TEST(CategoryTests, PredefinedFormsAreUnconstrained) {
    EXPECT_EQ(data::numeric()->describe(), "Numeric");
    EXPECT_EQ(data::collection()->describe(), "Collection(element type: None)");
    EXPECT_EQ(data::sequenceable()->describe(), "Sequenceable(element type: None)");
    EXPECT_EQ(data::numeric().get(), data::numeric().get());
}

// FR-024, FR-007: Numeric membership.
TEST(CategoryCompatibilityTests, NumericAcceptsIntegerAndFloat) {
    EXPECT_TRUE(data::integer()->is_compatible_with(*data::numeric()));
    EXPECT_TRUE(data::floating()->is_compatible_with(*data::numeric()));
}

// FR-020: Numeric also includes Decimal.
TEST(CategoryCompatibilityTests, NumericAcceptsDecimal) {
    EXPECT_TRUE(data::decimal()->is_compatible_with(*data::numeric()));
    EXPECT_TRUE(data::make_decimal(10U, 2U)->is_compatible_with(*data::numeric()));
}

TEST(CategoryCompatibilityTests, NumericRejectsString) {
    EXPECT_FALSE(data::string()->is_compatible_with(*data::numeric()));
}

TEST(CategoryCompatibilityTests, ProvidedCategoryNeverSatisfiesConcreteRequiredType) {
    EXPECT_FALSE(data::numeric()->is_compatible_with(*data::integer()));
    EXPECT_FALSE(data::collection()->is_compatible_with(*data::list()));
}

// FR-025: Collection membership and element constraint.
TEST(CategoryCompatibilityTests, CollectionAcceptsList) {
    EXPECT_TRUE(data::list()->is_compatible_with(*data::collection()));
}

// FR-020: Collection also includes Set and Map.
TEST(CategoryCompatibilityTests, CollectionAcceptsSetAndMap) {
    EXPECT_TRUE(data::set()->is_compatible_with(*data::collection()));
    EXPECT_TRUE(data::map()->is_compatible_with(*data::collection()));
}

TEST(CategoryCompatibilityTests, CollectionRejectsSequence) {
    EXPECT_FALSE(data::sequence()->is_compatible_with(*data::collection()));
}

TEST(CategoryCompatibilityTests, ElementConstraintAcceptsCompatibleProvidedElement) {
    const auto required = data::make_collection(data::int64());
    const auto provided = data::make_list(data::int32());
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(CategoryCompatibilityTests, ElementConstraintRejectsIncompatibleProvidedElement) {
    const auto required = data::make_collection(data::int32());
    const auto provided = data::make_list(data::int64());
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(CategoryCompatibilityTests, ElementConstraintRejectsProvidedTypeWithoutElementType) {
    const auto required = data::make_collection(data::int32());
    EXPECT_FALSE(data::list()->is_compatible_with(*required));
}

// FR-026: Sequenceable membership and element constraint.
TEST(CategoryCompatibilityTests, SequenceableAcceptsListAndSequence) {
    EXPECT_TRUE(data::list()->is_compatible_with(*data::sequenceable()));
    EXPECT_TRUE(data::sequence()->is_compatible_with(*data::sequenceable()));
}

// FR-020: Sequenceable also includes Set and Map.
TEST(CategoryCompatibilityTests, SequenceableAcceptsSetAndMap) {
    EXPECT_TRUE(data::set()->is_compatible_with(*data::sequenceable()));
    EXPECT_TRUE(data::map()->is_compatible_with(*data::sequenceable()));
}

// FR-021: the element constraint applies to a provided Set's element type.
TEST(CategoryCompatibilityTests, ElementConstraintAppliesToSetElementType) {
    const auto required = data::make_collection(data::integer());
    EXPECT_TRUE(data::make_set(data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::make_set(data::utf8_string())->is_compatible_with(*required));
    EXPECT_FALSE(data::set()->is_compatible_with(*required));
}

// FR-021: the element constraint applies to a provided Map's value type, not
// its key type.
TEST(CategoryCompatibilityTests, ElementConstraintAppliesToMapValueType) {
    const auto required = data::make_collection(data::integer());
    EXPECT_TRUE(data::make_map(data::utf8_string(), data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::make_map(data::int32(), data::utf8_string())->is_compatible_with(*required));
    EXPECT_FALSE(data::make_map(data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::map()->is_compatible_with(*required));
}

// FR-021: the Sequenceable constraint also dispatches to Set elements and Map
// values.
TEST(CategoryCompatibilityTests, SequenceableConstraintAppliesToSetAndMap) {
    const auto required = data::make_sequenceable(data::integer());
    EXPECT_TRUE(data::make_set(data::int32())->is_compatible_with(*required));
    EXPECT_TRUE(data::make_map(data::utf8_string(), data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::make_map(data::int32(), data::utf8_string())->is_compatible_with(*required));
    EXPECT_FALSE(data::set()->is_compatible_with(*required));
}

TEST(CategoryCompatibilityTests, SequenceableElementConstraintAppliesToConcreteList) {
    const auto required = data::make_sequenceable(data::int64());
    EXPECT_TRUE(data::make_list(data::int32())->is_compatible_with(*required));
    EXPECT_TRUE(data::make_sequence(data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::make_sequence()->is_compatible_with(*required));
}

// FR-027: category versus category by member-set inclusion.
TEST(CategoryCompatibilityTests, ProvidedCollectionSatisfiesRequiredSequenceable) {
    EXPECT_TRUE(data::collection()->is_compatible_with(*data::sequenceable()));
}

TEST(CategoryCompatibilityTests, ProvidedSequenceableDoesNotSatisfyRequiredCollection) {
    EXPECT_FALSE(data::sequenceable()->is_compatible_with(*data::collection()));
}

TEST(CategoryCompatibilityTests, SameCategoryIsCompatible) {
    EXPECT_TRUE(data::numeric()->is_compatible_with(*data::numeric()));
    EXPECT_TRUE(data::collection()->is_compatible_with(*data::collection()));
    EXPECT_TRUE(data::sequenceable()->is_compatible_with(*data::sequenceable()));
}

TEST(CategoryCompatibilityTests, NumericDoesNotSatisfyCollection) {
    EXPECT_FALSE(data::numeric()->is_compatible_with(*data::collection()));
}

TEST(CategoryCompatibilityTests, ConstrainedRequiredCategoryAcceptsConstrainedProvidedCategory) {
    const auto required = data::make_sequenceable(data::int64());
    const auto provided = data::make_collection(data::int32());
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(CategoryCompatibilityTests, ConstrainedRequiredCategoryRejectsUnconstrainedProvidedCategory) {
    const auto required = data::make_sequenceable(data::int64());
    EXPECT_FALSE(data::collection()->is_compatible_with(*required));
}

TEST(CategoryCompatibilityTests, ConstrainedRequiredCategoryRejectsIncompatibleProvidedElement) {
    const auto required = data::make_collection(data::int32());
    const auto provided = data::make_collection(data::int64());
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

}  // namespace
