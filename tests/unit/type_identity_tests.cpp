// Tests for type identity: identifiers, short names, descriptions, and
// immutability (US4; FR-001..005).

#include <gtest/gtest.h>

#include <string>
#include <thread>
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

namespace {

TEST(TypeIdentity, IdentifiersAreOrderedPrimitiveCompositeCategory) {
    // FR-002: primitive -> composite -> category order.
    EXPECT_LT(static_cast<int>(data::TypeId::Integer), static_cast<int>(data::TypeId::Float));
    EXPECT_LT(static_cast<int>(data::TypeId::Float), static_cast<int>(data::TypeId::String));
    EXPECT_LT(static_cast<int>(data::TypeId::String), static_cast<int>(data::TypeId::List));
    EXPECT_LT(static_cast<int>(data::TypeId::List), static_cast<int>(data::TypeId::Sequence));
    EXPECT_LT(static_cast<int>(data::TypeId::Sequence), static_cast<int>(data::TypeId::Numeric));
    EXPECT_LT(static_cast<int>(data::TypeId::Numeric),
              static_cast<int>(data::TypeId::Collection));
    EXPECT_LT(static_cast<int>(data::TypeId::Collection),
              static_cast<int>(data::TypeId::Sequenceable));
}

TEST(TypeIdentity, ShortNamesAreExact) {
    // FR-003: stable short names.
    EXPECT_EQ(data::short_name(data::TypeId::Integer), "Integer");
    EXPECT_EQ(data::short_name(data::TypeId::Float), "Float");
    EXPECT_EQ(data::short_name(data::TypeId::String), "String");
    EXPECT_EQ(data::short_name(data::TypeId::List), "List");
    EXPECT_EQ(data::short_name(data::TypeId::Sequence), "Sequence");
    EXPECT_EQ(data::short_name(data::TypeId::Numeric), "Numeric");
    EXPECT_EQ(data::short_name(data::TypeId::Collection), "Collection");
    EXPECT_EQ(data::short_name(data::TypeId::Sequenceable), "Sequenceable");
}

TEST(TypeIdentity, TypeExposesItsShortName) {
    EXPECT_EQ(data::make_integer().short_name(), "Integer");
    EXPECT_EQ(data::make_numeric().short_name(), "Numeric");
}

TEST(TypeIdentity, DescriptionFollowsFr005Format) {
    // FR-005 example from the spec.
    auto element = std::make_shared<const data::Type>(data::make_integer(
        data::IntegerEncoding::Signed, data::IntegerStorage::B32));
    auto list = data::make_list(element,
                                data::Storage(data::Storage::Mode::FixedSize, 10));
    EXPECT_EQ(list.describe(),
              "List(element type: Integer(encoding: Signed, storage: 32 bits), "
              "storage: Fixed Size(10))");
}

TEST(TypeIdentity, UnspecifiedPropertiesRenderAsNone) {
    EXPECT_EQ(data::make_integer().describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::make_float().describe(), "Float(storage: None)");
    EXPECT_EQ(data::make_string().describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::make_list().describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::make_sequence().describe(), "Sequence(element type: None)");
}

TEST(TypeIdentity, PartialDescriptionsMixValuesAndNone) {
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Unsigned).describe(),
              "Integer(encoding: Unsigned, storage: None)");
    EXPECT_EQ(data::make_string(std::nullopt,
                                data::Storage(data::Storage::Mode::InitialCapacity, 4))
                  .describe(),
              "String(encoding: None, storage: Initial Capacity(4))");
}

TEST(TypeIdentity, NestedDescriptionsRenderTheFullElementDescription) {
    auto inner = std::make_shared<const data::Type>(data::make_sequence(
        std::make_shared<const data::Type>(data::make_float(data::FloatStorage::B64))));
    auto outer = data::make_list(inner, data::Storage(data::Storage::Mode::VariableSize));
    EXPECT_EQ(outer.describe(),
              "List(element type: Sequence(element type: Float(storage: 64 bits)), "
              "storage: Variable Size)");
}

TEST(TypeIdentity, IdentityPropertiesAndLevelNeverChange) {
    // US4 scenario 3: inspecting a type does not change it.
    auto type = data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32);
    const auto id_before = type.id();
    const auto level_before = type.level();
    const auto description_before = type.describe();

    (void)type.is_compatible_with(data::make_integer());
    (void)type.check_compatibility(data::make_float());
    (void)type.describe();

    EXPECT_EQ(type.id(), id_before);
    EXPECT_EQ(type.level(), level_before);
    EXPECT_EQ(type.describe(), description_before);
}

TEST(TypeIdentity, RepeatedDescriptionRequestsReturnTheCachedText) {
    // The data type builds the description once and reuses it.
    auto type = data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B16);
    const auto* data_type = type.data_type();
    ASSERT_NE(data_type, nullptr);
    const std::string& first = data_type->describe();
    const std::string& second = data_type->describe();
    EXPECT_EQ(&first, &second);
    EXPECT_EQ(first, "Integer(encoding: Signed, storage: 16 bits)");
}

TEST(TypeIdentity, ConcurrentFirstDescriptionRequestsAreSafe) {
    // Concurrent first requests initialize the cache exactly once.
    auto type = data::make_list(
        std::make_shared<const data::Type>(data::make_integer(
            data::IntegerEncoding::Unsigned, data::IntegerStorage::B64)),
        data::Storage(data::Storage::Mode::FixedCapacity, 8));

    constexpr int kThreadCount = 8;
    std::vector<std::string> results(kThreadCount);
    std::vector<std::thread> threads;
    threads.reserve(kThreadCount);
    for (int i = 0; i < kThreadCount; ++i) {
        threads.emplace_back([&type, &results, i] { results[i] = type.describe(); });
    }
    for (auto& thread : threads) {
        thread.join();
    }

    const std::string expected =
        "List(element type: Integer(encoding: Unsigned, storage: 64 bits), "
        "storage: Fixed Capacity(8))";
    for (const auto& result : results) {
        EXPECT_EQ(result, expected);
    }
}

}  // namespace
