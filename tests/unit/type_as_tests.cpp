// Matching as<T>() access for all 16 type kinds and exact mismatch exceptions
// naming both types (FR-003, SC-006).

#include <gtest/gtest.h>

#include <stdexcept>

import data.type;
import data.data_type;
import data.primitive_type;
import data.composite_type;
import data.data_type_category;
import data.type_id;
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

using data::TypeId;

// FR-003: a matching request returns the contained concrete content.
TEST(TypeAsTests, MatchingRequestsReturnContentForAllSixteenKinds) {
    EXPECT_EQ(data::boolean()->as<data::BooleanType>()->id(), TypeId::Boolean);
    EXPECT_EQ(data::integer()->as<data::IntegerType>()->id(), TypeId::Integer);
    EXPECT_EQ(data::floating()->as<data::FloatType>()->id(), TypeId::Float);
    EXPECT_EQ(data::decimal()->as<data::DecimalType>()->id(), TypeId::Decimal);
    EXPECT_EQ(data::string()->as<data::StringType>()->id(), TypeId::String);
    EXPECT_EQ(data::date()->as<data::DateType>()->id(), TypeId::Date);
    EXPECT_EQ(data::time_type()->as<data::TimeType>()->id(), TypeId::Time);
    EXPECT_EQ(data::date_time()->as<data::DateTimeType>()->id(), TypeId::DateTime);
    EXPECT_EQ(data::duration()->as<data::DurationType>()->id(), TypeId::Duration);
    EXPECT_EQ(data::list()->as<data::ListType>()->id(), TypeId::List);
    EXPECT_EQ(data::set()->as<data::SetType>()->id(), TypeId::Set);
    EXPECT_EQ(data::map()->as<data::MapType>()->id(), TypeId::Map);
    EXPECT_EQ(data::sequence()->as<data::SequenceType>()->id(), TypeId::Sequence);
    EXPECT_EQ(data::numeric()->as<data::NumericCategory>()->id(), TypeId::Numeric);
    EXPECT_EQ(data::collection()->as<data::CollectionCategory>()->id(), TypeId::Collection);
    EXPECT_EQ(data::sequenceable()->as<data::SequenceableCategory>()->id(), TypeId::Sequenceable);
}

// FR-003: the returned content exposes the concrete properties.
TEST(TypeAsTests, ReturnedContentExposesConcreteProperties) {
    const auto decimal = data::make_decimal(12U, 4U);
    EXPECT_EQ(*decimal->as<data::DecimalType>()->precision(), 12U);
    EXPECT_EQ(*decimal->as<data::DecimalType>()->scale(), 4U);
    const auto time = data::make_time(data::TimeMode::Zoned);
    EXPECT_EQ(*time->as<data::TimeType>()->mode(), data::TimeMode::Zoned);
    const auto set = data::make_set(data::int32(), data::Ordering::Ordered);
    EXPECT_EQ(set->as<data::SetType>()->element_type().get(), data::int32().get());
}

// FR-003: a mismatched request throws with the exact message naming both the
// actual and the requested stable names.
TEST(TypeAsTests, MismatchedRequestThrowsWithBothNames) {
    try {
        (void)data::integer()->as<data::FloatType>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Integer, not Float.");
    }
}

TEST(TypeAsTests, MismatchedCategoryRequestThrowsWithBothNames) {
    try {
        (void)data::numeric()->as<data::CollectionCategory>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Numeric, not Collection.");
    }
}

TEST(TypeAsTests, MismatchedKindAcrossContentKindsThrows) {
    try {
        (void)data::map()->as<data::NumericCategory>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Map, not Numeric.");
    }
    try {
        (void)data::sequenceable()->as<data::SequenceType>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Sequenceable, not Sequence.");
    }
}

TEST(TypeAsTests, MatchingIntermediateAbstractionsReturnSharedHandles) {
    std::shared_ptr<const data::Type> primitive = data::int32();
    EXPECT_EQ(primitive->as<data::DataType>()->id(), TypeId::Integer);
    EXPECT_EQ(primitive->as<data::PrimitiveType>()->id(), TypeId::Integer);

    std::shared_ptr<const data::Type> composite = data::list();
    EXPECT_EQ(composite->as<data::DataType>()->id(), TypeId::List);
    EXPECT_EQ(composite->as<data::CompositeType>()->id(), TypeId::List);

    std::shared_ptr<const data::Type> category = data::numeric();
    EXPECT_EQ(category->as<data::DataTypeCategory>()->id(), TypeId::Numeric);
}

TEST(TypeAsTests, IntermediateMismatchUsesStableRequestedNames) {
    std::shared_ptr<const data::Type> integer = data::integer();
    try {
        (void)integer->as<data::CompositeType>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Integer, not Composite.");
    }

    std::shared_ptr<const data::Type> category = data::numeric();
    try {
        (void)category->as<data::DataType>();
        FAIL() << "expected std::invalid_argument";
    } catch (const std::invalid_argument& error) {
        EXPECT_STREQ(error.what(), "Type object's type is Numeric, not Data Type.");
    }
}

TEST(TypeAsTests, NarrowedHandleRetainsTheCompleteObject) {
    std::shared_ptr<const data::IntegerType> narrowed;
    std::weak_ptr<const data::Type> weak;
    {
        const std::shared_ptr<const data::Type> original = data::make_integer(
            data::IntegerEncoding::Signed, data::IntegerStorage::B32);
        weak = original;
        narrowed = original->as<data::IntegerType>();
    }

    EXPECT_FALSE(weak.expired());
    EXPECT_EQ(narrowed->storage(), data::IntegerStorage::B32);
    narrowed.reset();
    EXPECT_TRUE(weak.expired());
}

TEST(TypeAsTests, NarrowedHandleUsesTheSameControlBlock) {
    const std::shared_ptr<const data::Type> original = data::int32();
    const auto narrowed = original->as<data::IntegerType>();

    EXPECT_FALSE(original.owner_before(narrowed));
    EXPECT_FALSE(narrowed.owner_before(original));
}

}  // namespace
