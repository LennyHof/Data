// Complete inventory of the predefined type forms: the 20 Phase 1 forms and
// the 18 Phase 2 forms (FR-013, FR-018, FR-020, FR-022, FR-024..026).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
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

using data::TypeId;
using data::TypeLevel;

// 1: unspecified Integer.
TEST(PredefinedTypesTests, UnspecifiedInteger) {
    EXPECT_EQ(data::integer()->id(), TypeId::Integer);
    EXPECT_EQ(data::integer()->describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::integer()->level(), TypeLevel::Compare);
}

// 2-5: signed Integers at 8, 16, 32, and 64 bits.
TEST(PredefinedTypesTests, SignedIntegers) {
    EXPECT_EQ(data::int8()->describe(), "Integer(encoding: Signed, storage: 8 bits)");
    EXPECT_EQ(data::int16()->describe(), "Integer(encoding: Signed, storage: 16 bits)");
    EXPECT_EQ(data::int32()->describe(), "Integer(encoding: Signed, storage: 32 bits)");
    EXPECT_EQ(data::int64()->describe(), "Integer(encoding: Signed, storage: 64 bits)");
    EXPECT_EQ(data::int8()->level(), TypeLevel::Access);
    EXPECT_EQ(data::int64()->level(), TypeLevel::Access);
}

// 6-9: unsigned Integers at 8, 16, 32, and 64 bits.
TEST(PredefinedTypesTests, UnsignedIntegers) {
    EXPECT_EQ(data::uint8()->describe(), "Integer(encoding: Unsigned, storage: 8 bits)");
    EXPECT_EQ(data::uint16()->describe(), "Integer(encoding: Unsigned, storage: 16 bits)");
    EXPECT_EQ(data::uint32()->describe(), "Integer(encoding: Unsigned, storage: 32 bits)");
    EXPECT_EQ(data::uint64()->describe(), "Integer(encoding: Unsigned, storage: 64 bits)");
    EXPECT_EQ(data::uint8()->level(), TypeLevel::Access);
}

// 10: unspecified Float.
TEST(PredefinedTypesTests, UnspecifiedFloat) {
    EXPECT_EQ(data::floating()->id(), TypeId::Float);
    EXPECT_EQ(data::floating()->describe(), "Float(storage: None)");
    EXPECT_EQ(data::floating()->level(), TypeLevel::Compare);
}

// 11-12: 32- and 64-bit Floats.
TEST(PredefinedTypesTests, SizedFloats) {
    EXPECT_EQ(data::float32()->describe(), "Float(storage: 32 bits)");
    EXPECT_EQ(data::float64()->describe(), "Float(storage: 64 bits)");
    EXPECT_EQ(data::float32()->level(), TypeLevel::Access);
    EXPECT_EQ(data::float64()->level(), TypeLevel::Access);
}

// 13: unspecified String.
TEST(PredefinedTypesTests, UnspecifiedString) {
    EXPECT_EQ(data::string()->id(), TypeId::String);
    EXPECT_EQ(data::string()->describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::string()->level(), TypeLevel::Compare);
}

// 14-15: Byte and UTF-8 Variable Size Strings.
TEST(PredefinedTypesTests, EncodedVariableSizeStrings) {
    EXPECT_EQ(data::byte_string()->describe(), "String(encoding: Byte, storage: Variable Size)");
    EXPECT_EQ(data::utf8_string()->describe(), "String(encoding: UTF-8, storage: Variable Size)");
    EXPECT_EQ(data::byte_string()->level(), TypeLevel::Access);
    EXPECT_EQ(data::utf8_string()->level(), TypeLevel::Access);
}

// 16: unspecified List.
TEST(PredefinedTypesTests, UnspecifiedList) {
    EXPECT_EQ(data::list()->id(), TypeId::List);
    EXPECT_EQ(data::list()->describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::list()->level(), TypeLevel::Compare);
}

// 17: unspecified Sequence.
TEST(PredefinedTypesTests, UnspecifiedSequence) {
    EXPECT_EQ(data::sequence()->id(), TypeId::Sequence);
    EXPECT_EQ(data::sequence()->describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::sequence()->level(), TypeLevel::Compare);
}

// 18: unspecified Numeric category.
TEST(PredefinedTypesTests, UnspecifiedNumeric) {
    EXPECT_EQ(data::numeric()->id(), TypeId::Numeric);
    EXPECT_EQ(data::numeric()->describe(), "Numeric");
    EXPECT_EQ(data::numeric()->level(), TypeLevel::Compare);
}

// 19: unconstrained Collection category.
TEST(PredefinedTypesTests, UnconstrainedCollection) {
    EXPECT_EQ(data::collection()->id(), TypeId::Collection);
    EXPECT_EQ(data::collection()->describe(), "Collection(element type: None)");
    EXPECT_EQ(data::collection()->level(), TypeLevel::Compare);
}

// 20: unconstrained Sequenceable category.
TEST(PredefinedTypesTests, UnconstrainedSequenceable) {
    EXPECT_EQ(data::sequenceable()->id(), TypeId::Sequenceable);
    EXPECT_EQ(data::sequenceable()->describe(), "Sequenceable(element type: None)");
    EXPECT_EQ(data::sequenceable()->level(), TypeLevel::Compare);
}

// An unspecified predefined type imposes no constraint when used as required.
TEST(PredefinedTypesTests, UnspecifiedPredefinedTypesImposeNoConstraint) {
    EXPECT_TRUE(data::int32()->is_compatible_with(*data::integer()));
    EXPECT_TRUE(data::float64()->is_compatible_with(*data::floating()));
    EXPECT_TRUE(data::utf8_string()->is_compatible_with(*data::string()));
}

// Phase 2 forms 21-23: unconstrained Boolean, Decimal, and Date.
TEST(PredefinedTypesTests, UnconstrainedBooleanDecimalAndDate) {
    EXPECT_EQ(data::boolean()->id(), TypeId::Boolean);
    EXPECT_EQ(data::boolean()->describe(), "Boolean");
    EXPECT_EQ(data::boolean()->level(), TypeLevel::Access);
    EXPECT_EQ(data::decimal()->id(), TypeId::Decimal);
    EXPECT_EQ(data::decimal()->describe(), "Decimal(precision: None, scale: None)");
    EXPECT_EQ(data::decimal()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::date()->id(), TypeId::Date);
    EXPECT_EQ(data::date()->describe(), "Date");
    EXPECT_EQ(data::date()->level(), TypeLevel::Access);
}

// Phase 2 forms 24-26: unconstrained, Local, and Zoned Time.
TEST(PredefinedTypesTests, TimeForms) {
    EXPECT_EQ(data::time_type()->id(), TypeId::Time);
    EXPECT_EQ(data::time_type()->describe(), "Time(mode: None)");
    EXPECT_EQ(data::time_type()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::local_time()->describe(), "Time(mode: Local)");
    EXPECT_EQ(data::local_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::zoned_time()->describe(), "Time(mode: Zoned)");
    EXPECT_EQ(data::zoned_time()->level(), TypeLevel::Access);
}

// Phase 2 forms 27-29: unconstrained, Local, and Zoned DateTime.
TEST(PredefinedTypesTests, DateTimeForms) {
    EXPECT_EQ(data::date_time()->id(), TypeId::DateTime);
    EXPECT_EQ(data::date_time()->describe(), "DateTime(mode: None)");
    EXPECT_EQ(data::date_time()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::local_date_time()->describe(), "DateTime(mode: Local)");
    EXPECT_EQ(data::local_date_time()->level(), TypeLevel::Access);
    EXPECT_EQ(data::zoned_date_time()->describe(), "DateTime(mode: Zoned)");
    EXPECT_EQ(data::zoned_date_time()->level(), TypeLevel::Access);
}

// Phase 2 forms 30-32: unconstrained, year-to-month, and day-to-second
// Duration.
TEST(PredefinedTypesTests, DurationForms) {
    EXPECT_EQ(data::duration()->id(), TypeId::Duration);
    EXPECT_EQ(data::duration()->describe(), "Duration(unit group: None, resolution: None)");
    EXPECT_EQ(data::duration()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::year_to_month_duration()->describe(),
              "Duration(unit group: Year To Month, resolution: None)");
    EXPECT_EQ(data::year_to_month_duration()->level(), TypeLevel::Access);
    EXPECT_EQ(data::day_to_second_duration()->describe(),
              "Duration(unit group: Day To Second, resolution: None)");
    EXPECT_EQ(data::day_to_second_duration()->level(), TypeLevel::Access);
}

// Phase 2 forms 33-35: unconstrained, ordered, and unordered Set.
TEST(PredefinedTypesTests, SetForms) {
    EXPECT_EQ(data::set()->id(), TypeId::Set);
    EXPECT_EQ(data::set()->describe(), "Set(element type: None, ordering: None)");
    EXPECT_EQ(data::set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::ordered_set()->describe(), "Set(element type: None, ordering: Ordered)");
    EXPECT_EQ(data::ordered_set()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::unordered_set()->describe(), "Set(element type: None, ordering: Unordered)");
    EXPECT_EQ(data::unordered_set()->level(), TypeLevel::Compare);
}

// Phase 2 forms 36-38: unconstrained, ordered, and unordered Map.
TEST(PredefinedTypesTests, MapForms) {
    EXPECT_EQ(data::map()->id(), TypeId::Map);
    EXPECT_EQ(data::map()->describe(), "Map(key type: None, value type: None, key ordering: None)");
    EXPECT_EQ(data::map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::ordered_map()->describe(),
              "Map(key type: None, value type: None, key ordering: Ordered)");
    EXPECT_EQ(data::ordered_map()->level(), TypeLevel::Compare);
    EXPECT_EQ(data::unordered_map()->describe(),
              "Map(key type: None, value type: None, key ordering: Unordered)");
    EXPECT_EQ(data::unordered_map()->level(), TypeLevel::Compare);
}

// Every new predefined accessor returns one shared instance.
TEST(PredefinedTypesTests, NewPredefinedAccessorsShareInstances) {
    EXPECT_EQ(data::boolean().get(), data::boolean().get());
    EXPECT_EQ(data::decimal().get(), data::decimal().get());
    EXPECT_EQ(data::date().get(), data::date().get());
    EXPECT_EQ(data::local_time().get(), data::local_time().get());
    EXPECT_EQ(data::zoned_date_time().get(), data::zoned_date_time().get());
    EXPECT_EQ(data::day_to_second_duration().get(), data::day_to_second_duration().get());
    EXPECT_EQ(data::ordered_set().get(), data::ordered_set().get());
    EXPECT_EQ(data::unordered_map().get(), data::unordered_map().get());
}

}  // namespace
