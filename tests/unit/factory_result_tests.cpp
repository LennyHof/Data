#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

import data.type;
import data.storage;
import data.time_mode;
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
import data.set_type;
import data.map_type;
import data.sequence_type;
import data.numeric_category;
import data.collection_category;
import data.sequenceable_category;

static_assert(std::same_as<decltype(data::make_boolean()),
                           std::shared_ptr<const data::BooleanType>>);
static_assert(std::same_as<decltype(data::make_integer()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::make_float()),
                           std::shared_ptr<const data::FloatType>>);
static_assert(std::same_as<decltype(data::make_decimal()),
                           std::shared_ptr<const data::DecimalType>>);
static_assert(std::same_as<decltype(data::make_string()),
                           std::shared_ptr<const data::StringType>>);
static_assert(std::same_as<decltype(data::make_date()),
                           std::shared_ptr<const data::DateType>>);
static_assert(std::same_as<decltype(data::make_time()),
                           std::shared_ptr<const data::TimeType>>);
static_assert(std::same_as<decltype(data::make_date_time()),
                           std::shared_ptr<const data::DateTimeType>>);
static_assert(std::same_as<decltype(data::make_duration()),
                           std::shared_ptr<const data::DurationType>>);
static_assert(std::same_as<decltype(data::make_list()),
                           std::shared_ptr<const data::ListType>>);
static_assert(std::same_as<decltype(data::make_set()),
                           std::shared_ptr<const data::SetType>>);
static_assert(std::same_as<decltype(data::make_map()),
                           std::shared_ptr<const data::MapType>>);
static_assert(std::same_as<decltype(data::make_sequence()),
                           std::shared_ptr<const data::SequenceType>>);
static_assert(std::same_as<decltype(data::make_numeric()),
                           std::shared_ptr<const data::NumericCategory>>);
static_assert(std::same_as<decltype(data::make_collection()),
                           std::shared_ptr<const data::CollectionCategory>>);
static_assert(std::same_as<decltype(data::make_sequenceable()),
                           std::shared_ptr<const data::SequenceableCategory>>);

static_assert(std::same_as<decltype(data::integer()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::int32()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::int8()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::int16()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::int64()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::uint8()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::uint16()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::uint32()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::uint64()),
                           std::shared_ptr<const data::IntegerType>>);
static_assert(std::same_as<decltype(data::floating()),
                           std::shared_ptr<const data::FloatType>>);
static_assert(std::same_as<decltype(data::float32()),
                           std::shared_ptr<const data::FloatType>>);
static_assert(std::same_as<decltype(data::float64()),
                           std::shared_ptr<const data::FloatType>>);
static_assert(std::same_as<decltype(data::boolean()),
                           std::shared_ptr<const data::BooleanType>>);
static_assert(std::same_as<decltype(data::decimal()),
                           std::shared_ptr<const data::DecimalType>>);
static_assert(std::same_as<decltype(data::string()),
                           std::shared_ptr<const data::StringType>>);
static_assert(std::same_as<decltype(data::byte_string()),
                           std::shared_ptr<const data::StringType>>);
static_assert(std::same_as<decltype(data::utf8_string()),
                           std::shared_ptr<const data::StringType>>);
static_assert(std::same_as<decltype(data::date()),
                           std::shared_ptr<const data::DateType>>);
static_assert(std::same_as<decltype(data::time_type()),
                           std::shared_ptr<const data::TimeType>>);
static_assert(std::same_as<decltype(data::local_time()),
                           std::shared_ptr<const data::TimeType>>);
static_assert(std::same_as<decltype(data::zoned_time()),
                           std::shared_ptr<const data::TimeType>>);
static_assert(std::same_as<decltype(data::date_time()),
                           std::shared_ptr<const data::DateTimeType>>);
static_assert(std::same_as<decltype(data::local_date_time()),
                           std::shared_ptr<const data::DateTimeType>>);
static_assert(std::same_as<decltype(data::zoned_date_time()),
                           std::shared_ptr<const data::DateTimeType>>);
static_assert(std::same_as<decltype(data::duration()),
                           std::shared_ptr<const data::DurationType>>);
static_assert(std::same_as<decltype(data::year_to_month_duration()),
                           std::shared_ptr<const data::DurationType>>);
static_assert(std::same_as<decltype(data::day_to_second_duration()),
                           std::shared_ptr<const data::DurationType>>);
static_assert(std::same_as<decltype(data::list()),
                           std::shared_ptr<const data::ListType>>);
static_assert(std::same_as<decltype(data::set()),
                           std::shared_ptr<const data::SetType>>);
static_assert(std::same_as<decltype(data::ordered_set()),
                           std::shared_ptr<const data::SetType>>);
static_assert(std::same_as<decltype(data::unordered_set()),
                           std::shared_ptr<const data::SetType>>);
static_assert(std::same_as<decltype(data::map()),
                           std::shared_ptr<const data::MapType>>);
static_assert(std::same_as<decltype(data::ordered_map()),
                           std::shared_ptr<const data::MapType>>);
static_assert(std::same_as<decltype(data::unordered_map()),
                           std::shared_ptr<const data::MapType>>);
static_assert(std::same_as<decltype(data::sequence()),
                           std::shared_ptr<const data::SequenceType>>);
static_assert(std::same_as<decltype(data::numeric()),
                           std::shared_ptr<const data::NumericCategory>>);
static_assert(std::same_as<decltype(data::collection()),
                           std::shared_ptr<const data::CollectionCategory>>);
static_assert(std::same_as<decltype(data::sequenceable()),
                           std::shared_ptr<const data::SequenceableCategory>>);

TEST(FactoryResultTests, ConcretePropertiesAreAvailableWithoutConversion) {
    const auto integer = data::make_integer(
        data::IntegerEncoding::Signed, data::IntegerStorage::B64);
    EXPECT_EQ(integer->encoding(), data::IntegerEncoding::Signed);
    EXPECT_EQ(integer->storage(), data::IntegerStorage::B64);

    const auto list = data::make_list(
        integer, data::Storage(data::Storage::Mode::VariableSize));
    EXPECT_EQ(list->element_type(), integer);
}

TEST(FactoryResultTests, ConcreteHandlesConvertImplicitlyToGeneralType) {
    std::shared_ptr<const data::Type> general =
        data::make_map(data::int32(), data::utf8_string(), data::Ordering::Ordered);

    EXPECT_EQ(general->id(), data::TypeId::Map);
}
