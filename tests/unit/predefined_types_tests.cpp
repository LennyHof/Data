// Complete inventory of the 20 predefined type forms (US1; FR-013, FR-018,
// FR-020, FR-024..026).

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

TEST(PredefinedTypes, IntegerForms) {
    // FR-013: unspecified plus signed and unsigned at 8/16/32/64 bits.
    EXPECT_EQ(data::integer().describe(), "Integer(encoding: None, storage: None)");
    EXPECT_EQ(data::integer().level(), data::TypeLevel::Compare);

    EXPECT_EQ(data::int8().describe(), "Integer(encoding: Signed, storage: 8 bits)");
    EXPECT_EQ(data::int16().describe(), "Integer(encoding: Signed, storage: 16 bits)");
    EXPECT_EQ(data::int32().describe(), "Integer(encoding: Signed, storage: 32 bits)");
    EXPECT_EQ(data::int64().describe(), "Integer(encoding: Signed, storage: 64 bits)");
    EXPECT_EQ(data::uint8().describe(), "Integer(encoding: Unsigned, storage: 8 bits)");
    EXPECT_EQ(data::uint16().describe(), "Integer(encoding: Unsigned, storage: 16 bits)");
    EXPECT_EQ(data::uint32().describe(), "Integer(encoding: Unsigned, storage: 32 bits)");
    EXPECT_EQ(data::uint64().describe(), "Integer(encoding: Unsigned, storage: 64 bits)");

    for (const auto* predefined :
         {&data::int8(), &data::int16(), &data::int32(), &data::int64(), &data::uint8(),
          &data::uint16(), &data::uint32(), &data::uint64()}) {
        EXPECT_EQ(predefined->id(), data::TypeId::Integer);
        EXPECT_EQ(predefined->level(), data::TypeLevel::Access);
    }
}

TEST(PredefinedTypes, FloatForms) {
    // FR-013: unspecified plus 32- and 64-bit.
    EXPECT_EQ(data::floating().describe(), "Float(storage: None)");
    EXPECT_EQ(data::floating().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::float32().describe(), "Float(storage: 32 bits)");
    EXPECT_EQ(data::float64().describe(), "Float(storage: 64 bits)");
    EXPECT_EQ(data::float32().level(), data::TypeLevel::Access);
    EXPECT_EQ(data::float64().level(), data::TypeLevel::Access);
}

TEST(PredefinedTypes, StringForms) {
    // FR-013: unspecified plus Byte/Variable Size and UTF-8/Variable Size.
    EXPECT_EQ(data::string().describe(), "String(encoding: None, storage: None)");
    EXPECT_EQ(data::string().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::byte_string().describe(),
              "String(encoding: Byte, storage: Variable Size)");
    EXPECT_EQ(data::utf8_string().describe(),
              "String(encoding: UTF-8, storage: Variable Size)");
    EXPECT_EQ(data::byte_string().level(), data::TypeLevel::Access);
    EXPECT_EQ(data::utf8_string().level(), data::TypeLevel::Access);
}

TEST(PredefinedTypes, CompositeForms) {
    // FR-018, FR-020: unspecified List and Sequence.
    EXPECT_EQ(data::list().describe(), "List(element type: None, storage: None)");
    EXPECT_EQ(data::list().id(), data::TypeId::List);
    EXPECT_EQ(data::list().level(), data::TypeLevel::Compare);

    EXPECT_EQ(data::sequence().describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::sequence().id(), data::TypeId::Sequence);
    EXPECT_EQ(data::sequence().level(), data::TypeLevel::Compare);
}

TEST(PredefinedTypes, CategoryForms) {
    // FR-024..026: unspecified and unconstrained categories.
    EXPECT_EQ(data::numeric().describe(), "Numeric");
    EXPECT_EQ(data::numeric().id(), data::TypeId::Numeric);
    EXPECT_TRUE(data::numeric().is_category());

    EXPECT_EQ(data::collection().describe(), "Collection(element type: None)");
    EXPECT_EQ(data::collection().id(), data::TypeId::Collection);
    EXPECT_TRUE(data::collection().is_category());

    EXPECT_EQ(data::sequenceable().describe(), "Sequenceable(element type: None)");
    EXPECT_EQ(data::sequenceable().id(), data::TypeId::Sequenceable);
    EXPECT_TRUE(data::sequenceable().is_category());

    for (const auto* predefined :
         {&data::numeric(), &data::collection(), &data::sequenceable()}) {
        EXPECT_EQ(predefined->level(), data::TypeLevel::Compare);
    }
}

}  // namespace
