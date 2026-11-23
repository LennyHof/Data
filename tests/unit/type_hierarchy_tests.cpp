#include <gtest/gtest.h>

#include <type_traits>

import data.type;
import data.data_type;
import data.primitive_type;
import data.composite_type;
import data.data_type_category;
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

static_assert(std::derived_from<data::DataType, data::Type>);
static_assert(std::derived_from<data::DataTypeCategory, data::Type>);
static_assert(std::derived_from<data::PrimitiveType, data::DataType>);
static_assert(std::derived_from<data::CompositeType, data::DataType>);

static_assert(std::derived_from<data::BooleanType, data::PrimitiveType>);
static_assert(std::derived_from<data::IntegerType, data::PrimitiveType>);
static_assert(std::derived_from<data::FloatType, data::PrimitiveType>);
static_assert(std::derived_from<data::DecimalType, data::PrimitiveType>);
static_assert(std::derived_from<data::StringType, data::PrimitiveType>);
static_assert(std::derived_from<data::DateType, data::PrimitiveType>);
static_assert(std::derived_from<data::TimeType, data::PrimitiveType>);
static_assert(std::derived_from<data::DateTimeType, data::PrimitiveType>);
static_assert(std::derived_from<data::DurationType, data::PrimitiveType>);
static_assert(std::derived_from<data::ListType, data::CompositeType>);
static_assert(std::derived_from<data::SetType, data::CompositeType>);
static_assert(std::derived_from<data::MapType, data::CompositeType>);
static_assert(std::derived_from<data::SequenceType, data::CompositeType>);
static_assert(std::derived_from<data::NumericCategory, data::DataTypeCategory>);
static_assert(std::derived_from<data::CollectionCategory, data::DataTypeCategory>);
static_assert(std::derived_from<data::SequenceableCategory, data::DataTypeCategory>);

static_assert(!std::is_copy_constructible_v<data::Type>);
static_assert(!std::is_copy_constructible_v<data::DataType>);
static_assert(!std::is_copy_constructible_v<data::DataTypeCategory>);

TEST(TypeHierarchyTests, ConcreteKindsRetainCommonTypeOperations) {
    std::shared_ptr<const data::Type> general = data::make_integer(
        data::IntegerEncoding::Signed, data::IntegerStorage::B32);

    EXPECT_EQ(general->id(), data::TypeId::Integer);
    EXPECT_EQ(general->describe(), "Integer(encoding: Signed, storage: 32 bits)");
}
