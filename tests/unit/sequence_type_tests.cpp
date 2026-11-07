// Sequence construction, optional element type, level, description, predefined
// form (FR-019, FR-020, FR-023), and recursive element compatibility (FR-019).

#include <gtest/gtest.h>

#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.integer_type;
import data.sequence_type;

namespace {

using data::TypeId;
using data::TypeLevel;

TEST(SequenceTypeTests, UnspecifiedSequenceIdentifiesAsSequence) {
    EXPECT_EQ(data::make_sequence()->id(), TypeId::Sequence);
}

TEST(SequenceTypeTests, UnspecifiedSequenceReportsCompare) {
    EXPECT_EQ(data::make_sequence()->level(), TypeLevel::Compare);
}

TEST(SequenceTypeTests, UnspecifiedSequenceDescribesElementAsNone) {
    EXPECT_EQ(data::make_sequence()->describe(), "Sequence(element type: None)");
}

TEST(SequenceTypeTests, DescriptionRendersTheNestedElementType) {
    EXPECT_EQ(data::make_sequence(data::int32())->describe(),
              "Sequence(element type: Integer(encoding: Signed, storage: 32 bits))");
}

TEST(SequenceTypeTests, AccessElementReportsAccess) {
    EXPECT_EQ(data::make_sequence(data::int32())->level(), TypeLevel::Access);
}

TEST(SequenceTypeTests, CompareElementReportsCompare) {
    EXPECT_EQ(data::make_sequence(data::integer())->level(), TypeLevel::Compare);
}

TEST(SequenceTypeTests, PredefinedFormMatchesTheSpecification) {
    EXPECT_EQ(data::sequence()->describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::sequence().get(), data::sequence().get());
}

// Compatibility (FR-019): unconstrained requirement accepts any Sequence.
TEST(SequenceCompatibilityTests, UnconstrainedRequirementAcceptsAnySequence) {
    EXPECT_TRUE(data::make_sequence(data::int32())->is_compatible_with(*data::sequence()));
    EXPECT_TRUE(data::make_sequence()->is_compatible_with(*data::sequence()));
}

TEST(SequenceCompatibilityTests, CompatibleElementTypesAreCompatible) {
    const auto provided = data::make_sequence(data::int32());
    const auto required = data::make_sequence(data::int64());
    EXPECT_TRUE(provided->is_compatible_with(*required));
}

TEST(SequenceCompatibilityTests, IncompatibleElementTypesAreIncompatible) {
    const auto provided = data::make_sequence(data::int64());
    const auto required = data::make_sequence(data::int32());
    EXPECT_FALSE(provided->is_compatible_with(*required));
}

TEST(SequenceCompatibilityTests, MissingProvidedElementTypeIsIncompatible) {
    const auto required = data::make_sequence(data::int32());
    EXPECT_FALSE(data::make_sequence()->is_compatible_with(*required));
}

TEST(SequenceCompatibilityTests, NestedElementFailureReportsTheElementPosition) {
    const auto provided = data::make_sequence(data::int64());
    const auto required = data::make_sequence(data::int32());
    const auto result = provided->check_compatibility(*required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type"), std::string::npos);
}

}  // namespace
