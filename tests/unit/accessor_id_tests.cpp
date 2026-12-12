#include <gtest/gtest.h>

#include <stdexcept>

import data.accessor_id;
import data.storage;
import data.type;
import data.ordering;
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

namespace {

using data::AccessorId;

TEST(AccessorIdTests, EnumerationNamesAreCompleteAndStable) {
    static_assert(static_cast<int>(AccessorId::Boolean) == 0);
    static_assert(static_cast<int>(AccessorId::Sequence) == 17);
    EXPECT_EQ(data::accessor_id_name(AccessorId::Boolean), "Boolean");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Int), "Int");
    EXPECT_EQ(data::accessor_id_name(AccessorId::UInt), "UInt");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Float), "Float");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Decimal), "Decimal");
    EXPECT_EQ(data::accessor_id_name(AccessorId::ByteString), "ByteString");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Utf8String), "Utf8String");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Date), "Date");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Time), "Time");
    EXPECT_EQ(data::accessor_id_name(AccessorId::ZonedTime), "ZonedTime");
    EXPECT_EQ(data::accessor_id_name(AccessorId::DateTime), "DateTime");
    EXPECT_EQ(data::accessor_id_name(AccessorId::ZonedDateTime), "ZonedDateTime");
    EXPECT_EQ(data::accessor_id_name(AccessorId::YearToMonthDuration), "YearToMonthDuration");
    EXPECT_EQ(data::accessor_id_name(AccessorId::DayToSecondDuration), "DayToSecondDuration");
    EXPECT_EQ(data::accessor_id_name(AccessorId::List), "List");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Set), "Set");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Map), "Map");
    EXPECT_EQ(data::accessor_id_name(AccessorId::Sequence), "Sequence");
}

TEST(AccessorIdTests, InvalidIdentifierIsRejected) {
    EXPECT_THROW(
        data::accessor_id_name(static_cast<AccessorId>(999)),
        std::invalid_argument);
}

TEST(AccessorIdTests, AccessLevelPrimitiveTypesUseTheirFixedIdentifiers) {
    EXPECT_EQ(data::make_boolean()->accessor_id(), AccessorId::Boolean);
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32)
                  ->accessor_id(),
              AccessorId::Int);
    EXPECT_EQ(data::make_integer(data::IntegerEncoding::Unsigned, data::IntegerStorage::B32)
                  ->accessor_id(),
              AccessorId::UInt);
    EXPECT_EQ(data::make_float(data::FloatStorage::B64)->accessor_id(), AccessorId::Float);
    EXPECT_EQ(data::make_decimal(10U, 2U)->accessor_id(), AccessorId::Decimal);
    EXPECT_EQ(data::make_date()->accessor_id(), AccessorId::Date);
    EXPECT_EQ(data::make_time(data::TimeMode::Local)->accessor_id(), AccessorId::Time);
    EXPECT_EQ(data::make_time(data::TimeMode::Zoned)->accessor_id(), AccessorId::ZonedTime);
    EXPECT_EQ(data::make_date_time(data::TimeMode::Local)->accessor_id(),
              AccessorId::DateTime);
    EXPECT_EQ(data::make_date_time(data::TimeMode::Zoned)->accessor_id(),
              AccessorId::ZonedDateTime);
}

TEST(AccessorIdTests, StringAndDurationIdentifiersDependOnProperties) {
    const auto variable = data::Storage(data::Storage::Mode::VariableSize);
    EXPECT_EQ(data::make_string(data::StringEncoding::Byte, variable)->accessor_id(),
              AccessorId::ByteString);
    EXPECT_EQ(data::make_string(data::StringEncoding::Utf8, variable)->accessor_id(),
              AccessorId::Utf8String);
    EXPECT_EQ(data::make_duration(data::DurationUnitGroup::YearToMonth)->accessor_id(),
              AccessorId::YearToMonthDuration);
    EXPECT_EQ(data::make_duration(data::DurationUnitGroup::DayToSecond)->accessor_id(),
              AccessorId::DayToSecondDuration);
}

TEST(AccessorIdTests, AccessLevelCompositeTypesUseTheirFixedIdentifiers) {
    EXPECT_EQ(data::make_list(data::int32(),
                              data::Storage(data::Storage::Mode::VariableSize))
                  ->accessor_id(),
              AccessorId::List);
    EXPECT_EQ(data::make_set(data::int32(), data::Ordering::Ordered)->accessor_id(),
              AccessorId::Set);
    EXPECT_EQ(data::make_map(data::int32(), data::utf8_string(), data::Ordering::Ordered)
                  ->accessor_id(),
              AccessorId::Map);
    EXPECT_EQ(data::make_sequence(data::int32())->accessor_id(), AccessorId::Sequence);
}

TEST(AccessorIdTests, CompareLevelDataTypesAndCategoriesHaveNoIdentifier) {
    EXPECT_FALSE(data::make_integer()->accessor_id().has_value());
    EXPECT_FALSE(data::make_float()->accessor_id().has_value());
    EXPECT_FALSE(data::make_decimal()->accessor_id().has_value());
    EXPECT_FALSE(data::make_string()->accessor_id().has_value());
    EXPECT_FALSE(data::make_time()->accessor_id().has_value());
    EXPECT_FALSE(data::make_date_time()->accessor_id().has_value());
    EXPECT_FALSE(data::make_duration()->accessor_id().has_value());
    EXPECT_FALSE(data::make_list()->accessor_id().has_value());
    EXPECT_FALSE(data::make_set()->accessor_id().has_value());
    EXPECT_FALSE(data::make_map()->accessor_id().has_value());
    EXPECT_FALSE(data::make_sequence()->accessor_id().has_value());
    EXPECT_FALSE(data::make_numeric()->accessor_id().has_value());
    EXPECT_FALSE(data::make_collection()->accessor_id().has_value());
    EXPECT_FALSE(data::make_sequenceable()->accessor_id().has_value());
}

}  // namespace
