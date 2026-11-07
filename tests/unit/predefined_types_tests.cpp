// Complete inventory of the 20 predefined type forms from the spec's
// Predefined Types table (FR-013, FR-018, FR-020, FR-024..026).

#include <gtest/gtest.h>

import data.type;
import data.type_id;
import data.type_level;
import data.integer_type;
import data.float_type;
import data.string_type;
import data.list_type;
import data.sequence_type;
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

}  // namespace
