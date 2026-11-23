// Map construction, ordering names, optional key/value constraints,
// compatibility, levels, comparability, the ordered non-comparable key
// rejection with its exact diagnostic, and the predefined forms
// (FR-017, FR-018, FR-019).

#include <gtest/gtest.h>

#include <stdexcept>

import data.type;
import data.type_id;
import data.type_level;
import data.ordering;
import data.map_type;
import data.integer_type;
import data.string_type;
import data.sequence_type;
import data.set_type;

namespace {

using data::MapType;
using data::Ordering;
using data::TypeId;
using data::TypeLevel;

TEST(MapTypeTests, IdentifiesItself) {
    EXPECT_EQ(data::make_map()->id(), TypeId::Map);
    EXPECT_EQ(data::make_map()->describe(),
              "Map(key type: None, value type: None, key ordering: None)");
    EXPECT_EQ(data::make_map(data::int32(), data::utf8_string(), Ordering::Ordered)->describe(),
              "Map(key type: Integer(encoding: Signed, storage: 32 bits), "
              "value type: String(encoding: UTF-8, storage: Variable Size), "
              "key ordering: Ordered)");
}

// The key type, value type, and key ordering properties round-trip.
TEST(MapTypeTests, PropertiesRoundTrip) {
    const auto type = data::make_map(data::int32(), data::utf8_string(), Ordering::Unordered);
    const auto map = type->as<MapType>();
    EXPECT_EQ(map->key_type().get(), data::int32().get());
    EXPECT_EQ(map->value_type().get(), data::utf8_string().get());
    EXPECT_EQ(map->ordering(), Ordering::Unordered);
    EXPECT_EQ(data::make_map()->as<MapType>()->key_type(), nullptr);
    EXPECT_EQ(data::make_map()->as<MapType>()->value_type(), nullptr);
    EXPECT_FALSE(data::make_map()->as<MapType>()->ordering().has_value());
}

// FR-017: an ordered map with a specified non-comparable key type is rejected
// with the exact substituted diagnostic.
TEST(MapTypeTests, RejectsOrderedMapWithNonComparableKey) {
    try {
        (void)data::make_map(data::sequence(), data::int32(), Ordering::Ordered);
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(),
                     "An ordered map requires a key type that is comparable, but the specified "
                     "key type Sequence is not supported for comparison.");
    }
}

// An unordered map accepts a non-comparable key type.
TEST(MapTypeTests, UnorderedMapAcceptsNonComparableKey) {
    EXPECT_NO_THROW((void)data::make_map(data::sequence(), data::int32(), Ordering::Unordered));
    EXPECT_NO_THROW((void)data::make_map(data::sequence(), data::int32()));
}

// FR-018: Access only when key type, value type, and key ordering are all
// specified and both types are Access-level.
TEST(MapTypeTests, Levels) {
    EXPECT_EQ(data::make_map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_map(data::int32())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_map(data::int32(), data::utf8_string())->level(), TypeLevel::Compare);
    EXPECT_EQ(data::make_map(data::int32(), data::utf8_string(), Ordering::Ordered)->level(),
              TypeLevel::Access);
    EXPECT_EQ(data::make_map(data::integer(), data::utf8_string(), Ordering::Ordered)->level(),
              TypeLevel::Compare);
    EXPECT_EQ(data::make_map(data::int32(), data::string(), Ordering::Ordered)->level(),
              TypeLevel::Compare);
}

// FR-018: Map values are comparable only when key and value types are
// specified and both are comparable.
TEST(MapTypeTests, ValuesComparableOnlyWithComparableKeyAndValue) {
    EXPECT_TRUE(data::make_map(data::int32(), data::utf8_string())->values_comparable());
    EXPECT_TRUE(
        data::make_map(data::int32(), data::utf8_string(), Ordering::Unordered)->values_comparable());
    EXPECT_FALSE(data::make_map()->values_comparable());
    EXPECT_FALSE(data::make_map(data::int32())->values_comparable());
    EXPECT_FALSE(data::make_map(data::int32(), data::sequence())->values_comparable());
}

// FR-017: a required Map without constraints accepts any provided Map.
TEST(MapTypeTests, UnconstrainedRequirementAcceptsAnyMap) {
    EXPECT_TRUE(data::make_map()->is_compatible_with(*data::map()));
    EXPECT_TRUE(data::make_map(data::int32(), data::utf8_string(), Ordering::Ordered)
                    ->is_compatible_with(*data::map()));
}

// FR-017: each specified required key type must be present and recursively
// compatible.
TEST(MapTypeTests, KeyConstraintChecksProvidedKey) {
    const auto required = data::make_map(data::integer());
    EXPECT_TRUE(data::make_map(data::int32())->is_compatible_with(*required));
    EXPECT_FALSE(data::map()->is_compatible_with(*required));
    const auto int32_required = data::make_map(data::int32());
    EXPECT_FALSE(data::make_map(data::int64())->is_compatible_with(*int32_required));
}

// FR-017: each specified required value type must be present and recursively
// compatible.
TEST(MapTypeTests, ValueConstraintChecksProvidedValue) {
    const auto required = data::make_map(nullptr, data::string());
    EXPECT_TRUE(data::make_map(nullptr, data::utf8_string())->is_compatible_with(*required));
    EXPECT_FALSE(data::map()->is_compatible_with(*required));
    EXPECT_FALSE(data::make_map(nullptr, data::int32())->is_compatible_with(*required));
}

// FR-017: each specified required key ordering must be present and equal.
TEST(MapTypeTests, OrderingConstraintChecksProvidedOrdering) {
    const auto required = data::make_map(nullptr, nullptr, Ordering::Ordered);
    EXPECT_TRUE(data::make_map(data::int32(), data::int32(), Ordering::Ordered)
                    ->is_compatible_with(*required));
    EXPECT_FALSE(data::make_map(data::int32(), data::int32(), Ordering::Unordered)
                     ->is_compatible_with(*required));
    EXPECT_FALSE(data::map()->is_compatible_with(*required));
}

// Map and other composite kinds are incompatible both ways.
TEST(MapTypeTests, MapAndSetAreIncompatibleBothWays) {
    EXPECT_FALSE(data::map()->is_compatible_with(*data::set()));
    EXPECT_FALSE(data::set()->is_compatible_with(*data::map()));
}

// FR-019: the three predefined forms have exactly the documented properties.
TEST(MapTypeTests, PredefinedForms) {
    EXPECT_EQ(data::map()->describe(), "Map(key type: None, value type: None, key ordering: None)");
    EXPECT_EQ(data::map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::ordered_map()->describe(),
              "Map(key type: None, value type: None, key ordering: Ordered)");
    EXPECT_EQ(data::ordered_map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::unordered_map()->describe(),
              "Map(key type: None, value type: None, key ordering: Unordered)");
    EXPECT_EQ(data::unordered_map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::map().get(), data::map().get());
}

}  // namespace
