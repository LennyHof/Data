// Full type-level decision matrix (US3; FR-021..023, FR-028).

#include <gtest/gtest.h>

#include <memory>

import data.type;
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

TEST(TypeLevel, IntegerLevelMatrix) {
    // Access requires both encoding and storage (FR-022).
    EXPECT_EQ(data::make_integer().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Signed).level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_integer(std::nullopt, data::IntegerStorage::B32).level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32).level(),
        data::TypeLevel::Access);
}

TEST(TypeLevel, FloatLevelMatrix) {
    // Access requires storage (FR-022).
    EXPECT_EQ(data::make_float().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_float(data::FloatStorage::B64).level(), data::TypeLevel::Access);
}

TEST(TypeLevel, StringLevelMatrix) {
    // Access requires both encoding and storage (FR-022).
    EXPECT_EQ(data::make_string().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(std::nullopt,
                                data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_string(data::StringEncoding::Utf8,
                                data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Access);
}

TEST(TypeLevel, ListLevelMatrix) {
    // Access requires storage and an Access-level element type (FR-023).
    const auto access_element = shared(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32));
    const auto compare_element = shared(data::make_integer());

    EXPECT_EQ(data::make_list().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(access_element).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(compare_element,
                              data::Storage(data::Storage::Mode::FixedSize, 10))
                  .level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_list(access_element,
                              data::Storage(data::Storage::Mode::FixedSize, 10))
                  .level(),
              data::TypeLevel::Access);
}

TEST(TypeLevel, SequenceLevelMatrix) {
    // Access requires an Access-level element type (FR-023).
    const auto access_element = shared(data::make_float(data::FloatStorage::B32));
    const auto compare_element = shared(data::make_float());

    EXPECT_EQ(data::make_sequence().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(compare_element).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(access_element).level(), data::TypeLevel::Access);
}

TEST(TypeLevel, EveryCategoryReportsCompare) {
    // FR-028: categories always report Compare.
    EXPECT_EQ(data::make_numeric().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_collection().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequenceable().level(), data::TypeLevel::Compare);

    const auto access_element = shared(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B8));
    EXPECT_EQ(data::make_collection(access_element).level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequenceable(access_element).level(), data::TypeLevel::Compare);
}

TEST(TypeLevel, CategoryElementMakesCompositeCompare) {
    // A type that contains a category element is not fully specified (FR-021).
    const auto category_element = shared(data::make_numeric());
    EXPECT_EQ(data::make_list(category_element,
                              data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(category_element).level(), data::TypeLevel::Compare);
}

TEST(TypeLevel, NestedElementLevelsPropagate) {
    // Nested Access elements produce Access composites (FR-023).
    const auto int32_element = shared(
        data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32));
    const auto access_sequence = shared(data::make_sequence(int32_element));
    EXPECT_EQ(data::make_list(access_sequence,
                              data::Storage(data::Storage::Mode::InitialCapacity, 2))
                  .level(),
              data::TypeLevel::Access);

    const auto compare_inner_list = shared(data::make_list(int32_element));
    EXPECT_EQ(data::make_list(compare_inner_list,
                              data::Storage(data::Storage::Mode::VariableSize))
                  .level(),
              data::TypeLevel::Compare);
}

}  // namespace
