// Sequence construction, optional element type, predefined form (US1; FR-019,
// FR-020, FR-023) and Sequence compatibility (US2; FR-019).

#include <gtest/gtest.h>

#include <memory>
#include <string>

import data.type;
import data.type_id;
import data.type_level;
import data.integer_type;
import data.float_type;
import data.list_type;
import data.sequence_type;

namespace {

auto shared(data::Type type) -> std::shared_ptr<const data::Type> {
    return std::make_shared<const data::Type>(std::move(type));
}

TEST(SequenceType, ConstructionIdentifiesSequence) {
    auto type = data::make_sequence();
    EXPECT_EQ(type.id(), data::TypeId::Sequence);
    EXPECT_EQ(type.short_name(), "Sequence");
    EXPECT_FALSE(type.is_category());
}

TEST(SequenceType, OptionalElementTypeRenders) {
    EXPECT_EQ(data::make_sequence().describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::make_sequence(shared(data::float64())).describe(),
              "Sequence(element type: Float(storage: 64 bits))");
}

TEST(SequenceType, LevelsFollowFr023) {
    EXPECT_EQ(data::make_sequence().level(), data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(shared(data::floating())).level(),
              data::TypeLevel::Compare);
    EXPECT_EQ(data::make_sequence(shared(data::float32())).level(), data::TypeLevel::Access);
}

TEST(SequenceType, PredefinedFormMatchesFr020) {
    EXPECT_EQ(data::sequence().describe(), "Sequence(element type: None)");
    EXPECT_EQ(data::sequence().level(), data::TypeLevel::Compare);
}

// --- Compatibility (US2; FR-019) ---

TEST(SequenceCompatibility, UnconstrainedRequiredAcceptsAnySequence) {
    EXPECT_TRUE(data::sequence().is_compatible_with(data::sequence()));
    EXPECT_TRUE(
        data::make_sequence(shared(data::int32())).is_compatible_with(data::sequence()));
}

TEST(SequenceCompatibility, RequiredElementNeedsACompatibleProvidedElement) {
    auto required = data::make_sequence(shared(data::int64()));
    EXPECT_TRUE(data::make_sequence(shared(data::int32())).is_compatible_with(required));
    EXPECT_FALSE(data::sequence().is_compatible_with(required));
    EXPECT_FALSE(
        data::make_sequence(shared(data::uint32())).is_compatible_with(required));
}

TEST(SequenceCompatibility, NestedFailureReportsTheElementPosition) {
    auto provided = data::make_sequence(shared(data::uint32()));
    auto required = data::make_sequence(shared(data::int64()));
    auto result = provided.check_compatibility(required);
    EXPECT_FALSE(result.compatible);
    EXPECT_NE(result.details.find("element type of the provided Sequence"), std::string::npos);
}

TEST(SequenceCompatibility, SequenceAndListAreIncompatibleKinds) {
    // FR-014: composite types of different kinds are incompatible.
    EXPECT_FALSE(data::sequence().is_compatible_with(data::list()));
    EXPECT_FALSE(data::list().is_compatible_with(data::sequence()));
}

}  // namespace
