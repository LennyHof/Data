// Set construction, ordering names, optional element constraints,
// compatibility, levels, comparability, the ordered non-comparable rejection
// with its exact diagnostic, and the predefined forms (FR-014, FR-015, FR-016).

#include <gtest/gtest.h>

#include <stdexcept>

import data.type;
import data.type_id;
import data.type_level;
import data.ordering;
import data.set_type;
import data.integer_type;
import data.sequence_type;
import data.list_type;

namespace {

using data::Ordering;
using data::SetType;
using data::TypeId;
using data::TypeLevel;

TEST(SetTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_set()->id(), TypeId::Set);
    EXPECT_EQ(data::make_set()->describe(), "Set(element type: None, ordering: None)");
    EXPECT_EQ(data::make_set(data::int32(), Ordering::Ordered)->describe(),
              "Set(element type: Integer(encoding: Signed, storage: 32 bits), "
              "ordering: Ordered)");
}

// The ordering names are exact.
TEST(SetTypeTests, OrderingNamesAreExact) {
    EXPECT_EQ(data::ordering_name(Ordering::Ordered), "Ordered");
    EXPECT_EQ(data::ordering_name(Ordering::Unordered), "Unordered");
}

// The element type and ordering properties round-trip.
TEST(SetTypeTests, PropertiesRoundTrip) {
    const auto type = data::make_set(data::int32(), Ordering::Unordered);
    const auto set = type->as<SetType>();
    EXPECT_EQ(set->element_type().get(), data::int32().get());
    EXPECT_EQ(set->ordering(), Ordering::Unordered);
    EXPECT_EQ(data::make_set()->as<SetType>()->element_type(), nullptr);
    EXPECT_FALSE(data::make_set()->as<SetType>()->ordering().has_value());
}

// FR-014: an ordered set with a specified non-comparable element type is
// rejected with the exact substituted diagnostic.
TEST(SetTypeTests, RejectsOrderedSetWithNonComparableElement) {
    try {
        (void)data::make_set(data::sequence(), Ordering::Ordered);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(),
                     "An ordered set requires an element type that is comparable, but the "
                     "specified element type Sequence is not supported for comparison.");
    }
}

// An unordered set accepts a non-comparable element type.
TEST(SetTypeTests, UnorderedSetAcceptsNonComparableElement) {
    EXPECT_NO_THROW((void)data::make_set(data::sequence(), Ordering::Unordered));
    EXPECT_NO_THROW((void)data::make_set(data::sequence()));
}

// FR-015: Access only when element type and ordering are specified and the
// element type is Access-level.
TEST(SetTypeTests, Levels) {
    EXPECT_EQ(data::make_set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_set(data::int32())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_set(nullptr, Ordering::Ordered)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_set(data::integer(), Ordering::Ordered)->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_set(data::int32(), Ordering::Ordered)->level(), TypeLevel::Access);
    EXPECT_EQ(data::make_set(data::int32(), Ordering::Unordered)->level(), TypeLevel::Access);
}

// FR-015: Set values are comparable only when ordered with a specified
// comparable element type.
TEST(SetTypeTests, ValuesComparableOnlyWhenOrderedWithComparableElement) {
    EXPECT_TRUE(data::make_set(data::int32(), Ordering::Ordered)->values_comparable());
    EXPECT_FALSE(data::make_set(data::int32(), Ordering::Unordered)->values_comparable());
    EXPECT_FALSE(data::make_set(data::int32())->values_comparable());
    EXPECT_FALSE(data::make_set(nullptr, Ordering::Ordered)->values_comparable());
    EXPECT_FALSE(data::make_set()->values_comparable());
}

// FR-014: a required Set without constraints accepts any provided Set.
TEST(SetTypeTests, UnconstrainedRequirementAcceptsAnySet) {
    EXPECT_TRUE(data::make_set()->is_compatible_with(*data::set()));
    EXPECT_TRUE(data::make_set(data::int32(), Ordering::Ordered)->is_compatible_with(*data::set()));
}

// FR-014: each specified required element type must be present and
// recursively compatible.
TEST(SetTypeTests, ElementConstraintChecksProvidedElement) {
    const auto required = data::make_set(data::integer());
    EXPECT_TRUE(data::make_set(data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::set()->is_compatible_with(*required));
    const auto int32_required = data::make_set(data::int32());
    EXPECT_FALSE(data::make_set(data::int64())->is_compatible_with(*int32_required));
}

// FR-014: each specified required ordering must be present and equal.
TEST(SetTypeTests, OrderingConstraintChecksProvidedOrdering) {
    const auto required = data::make_set(nullptr, Ordering::Ordered);
    EXPECT_TRUE(data::make_set(data::int32(), Ordering::Ordered)->is_compatible_with(*required));
    EXPECT_FALSE(data::make_set(data::int32(), Ordering::Unordered)->is_compatible_with(*required));
    EXPECT_FALSE(data::set()->is_compatible_with(*required));
}

// Set and other composite kinds are incompatible both ways.
TEST(SetTypeTests, SetAndListAreIncompatibleBothWays) {
    EXPECT_FALSE(data::set()->is_compatible_with(*data::list()));
    EXPECT_FALSE(data::list()->is_compatible_with(*data::set()));
}

// FR-016: the three predefined forms have exactly the documented properties.
TEST(SetTypeTests, PredefinedForms) {
    EXPECT_EQ(data::set()->describe(), "Set(element type: None, ordering: None)");
    EXPECT_EQ(data::set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::ordered_set()->describe(), "Set(element type: None, ordering: Ordered)");
    EXPECT_EQ(data::ordered_set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::unordered_set()->describe(), "Set(element type: None, ordering: Unordered)");
    EXPECT_EQ(data::unordered_set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::set().get(), data::set().get());
}

}  // namespace
