// Identifier ordering, exact type ID names, description format, read-only
// identity (FR-002..005), and one-time thread-safe description caching.

#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <thread>
#include <type_traits>
#include <vector>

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

using data::Storage;
using data::TypeId;
using data::TypeLevel;

// FR-002: identifiers are ordered primitive, composite, then category.
TEST(TypeIdentityTests, IdentifiersAreOrderedPrimitiveCompositeCategory) {
    EXPECT_LT(static_cast<int>(TypeId::Integer), static_cast<int>(TypeId::List));
    EXPECT_LT(static_cast<int>(TypeId::Float), static_cast<int>(TypeId::List));
    EXPECT_LT(static_cast<int>(TypeId::String), static_cast<int>(TypeId::List));
    EXPECT_LT(static_cast<int>(TypeId::List), static_cast<int>(TypeId::Numeric));
    EXPECT_LT(static_cast<int>(TypeId::Sequence), static_cast<int>(TypeId::Numeric));
    EXPECT_LT(static_cast<int>(TypeId::Numeric), static_cast<int>(TypeId::Collection));
    EXPECT_LT(static_cast<int>(TypeId::Collection), static_cast<int>(TypeId::Sequenceable));
}

// FR-002: the 16 identifiers follow the exact mandated order.
TEST(TypeIdentityTests, SixteenIdentifiersFollowTheMandatedOrder) {
    EXPECT_EQ(static_cast<int>(TypeId::Boolean), 0);
    EXPECT_EQ(static_cast<int>(TypeId::Integer), 1);
    EXPECT_EQ(static_cast<int>(TypeId::Float), 2);
    EXPECT_EQ(static_cast<int>(TypeId::Decimal), 3);
    EXPECT_EQ(static_cast<int>(TypeId::String), 4);
    EXPECT_EQ(static_cast<int>(TypeId::Date), 5);
    EXPECT_EQ(static_cast<int>(TypeId::Time), 6);
    EXPECT_EQ(static_cast<int>(TypeId::DateTime), 7);
    EXPECT_EQ(static_cast<int>(TypeId::Duration), 8);
    EXPECT_EQ(static_cast<int>(TypeId::List), 9);
    EXPECT_EQ(static_cast<int>(TypeId::Set), 10);
    EXPECT_EQ(static_cast<int>(TypeId::Map), 11);
    EXPECT_EQ(static_cast<int>(TypeId::Sequence), 12);
    EXPECT_EQ(static_cast<int>(TypeId::Numeric), 13);
    EXPECT_EQ(static_cast<int>(TypeId::Collection), 14);
    EXPECT_EQ(static_cast<int>(TypeId::Sequenceable), 15);
}

// FR-002: every identifier has its exact stable type ID name.
TEST(TypeIdentityTests, TypeIdNamesAreStable) {
    EXPECT_EQ(data::type_id_name(TypeId::Boolean), "Boolean");
    EXPECT_EQ(data::type_id_name(TypeId::Integer), "Integer");
    EXPECT_EQ(data::type_id_name(TypeId::Float), "Float");
    EXPECT_EQ(data::type_id_name(TypeId::Decimal), "Decimal");
    EXPECT_EQ(data::type_id_name(TypeId::String), "String");
    EXPECT_EQ(data::type_id_name(TypeId::Date), "Date");
    EXPECT_EQ(data::type_id_name(TypeId::Time), "Time");
    EXPECT_EQ(data::type_id_name(TypeId::DateTime), "DateTime");
    EXPECT_EQ(data::type_id_name(TypeId::Duration), "Duration");
    EXPECT_EQ(data::type_id_name(TypeId::List), "List");
    EXPECT_EQ(data::type_id_name(TypeId::Set), "Set");
    EXPECT_EQ(data::type_id_name(TypeId::Map), "Map");
    EXPECT_EQ(data::type_id_name(TypeId::Sequence), "Sequence");
    EXPECT_EQ(data::type_id_name(TypeId::Numeric), "Numeric");
    EXPECT_EQ(data::type_id_name(TypeId::Collection), "Collection");
    EXPECT_EQ(data::type_id_name(TypeId::Sequenceable), "Sequenceable");
}

// FR-005: the description format, property order, None markers, storage
// rendering, and nested element descriptions.
TEST(TypeIdentityTests, DescriptionFormatMatchesTheSpecification) {
    EXPECT_EQ(data::make_integer()->describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::make_float()->describe(), "Float(storage: None)");
    EXPECT_EQ(data::make_string()->describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::make_list()->describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::make_sequence()->describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::make_numeric()->describe(), "Numeric");
    EXPECT_EQ(data::make_collection()->describe(), "Collection(element type: None)");
    EXPECT_EQ(data::make_sequenceable()->describe(), "Sequenceable(element type: None)");
}

TEST(TypeIdentityTests, SpecExampleDescriptionMatches) {
    const auto type = data::make_list(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32),
        Storage(Storage::Mode::FixedSize, 10));
    EXPECT_EQ(type->describe(),
              "List(element type: Integer(encoding: Signed, storage: 32 bits), "
              "storage: Fixed Size(10))");
}

// FR-004: Type is immutable and non-copyable; identity never changes.
TEST(TypeIdentityTests, TypeIsNonCopyable) {
    static_assert(!std::is_copy_constructible_v<data::Type>);
    static_assert(!std::is_copy_assignable_v<data::Type>);
    SUCCEED();
}

TEST(TypeIdentityTests, IdentityPropertiesAndLevelNeverChange) {
    const auto type = data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32);
    const auto id_before = type->id();
    const auto level_before = type->level();
    const auto description_before = type->describe();
    // Exercise the type, then confirm nothing observable changed.
    (void)type->is_compatible_with(*data::integer());
    (void)type->check_compatibility(*data::floating());
    EXPECT_EQ(type->id(), id_before);
    EXPECT_EQ(type->level(), level_before);
    EXPECT_EQ(type->describe(), description_before);
}

// Repeated description requests return the same cached description.
TEST(TypeIdentityTests, RepeatedDescriptionRequestsReturnTheSameText) {
    const auto type = data::make_list(data::int32(), Storage(Storage::Mode::FixedSize, 10));
    const auto first = type->describe();
    const auto second = type->describe();
    EXPECT_EQ(first, second);
}

// Concurrent first requests initialize the cache safely and agree.
TEST(TypeIdentityTests, ConcurrentFirstDescriptionRequestsAgree) {
    const auto type = data::make_list(
        data::make_integer(data::IntegerEncoding::Unsigned, data::IntegerStorage::B16),
        Storage(Storage::Mode::FixedCapacity, 32));
    constexpr int thread_count = 8;
    std::vector<std::string> results(thread_count);
    {
        std::vector<std::jthread> threads;
        threads.reserve(thread_count);
        for (int i = 0; i < thread_count; ++i) {
            threads.emplace_back([&results, &type, i] { results[i] = type->describe(); });
        }
    }
    const std::string expected =
        "List(element type: Integer(encoding: Unsigned, storage: 16 bits), "
        "storage: Fixed Capacity(32))";
    for (const auto& result : results) {
        EXPECT_EQ(result, expected);
    }
}

}  // namespace
