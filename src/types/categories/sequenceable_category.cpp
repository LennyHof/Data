module;

#include <memory>
#include <span>
#include <string>
#include <utility>

module data.sequenceable_category;

import data.type_id;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;
import data.list_type;
import data.sequence_type;
import data.set_type;
import data.map_type;
import data.collection_category;
import data.detail;

namespace data {

// Sequenceable values are never comparable (FR-005).
SequenceableCategory::SequenceableCategory(std::shared_ptr<const Type> element_type)
    : DataTypeCategory(kTypeId, /*values_comparable=*/false),
      element_(std::move(element_type)) {}

auto SequenceableCategory::members() const -> std::span<const TypeId> { return kMembers; }

// A required Sequenceable accepts a provided List, Sequence, Set, or Map that
// satisfies the element constraint, when one is specified (FR-020, FR-021).
// The constraint checks the element type of a List, Sequence, or Set and the
// value type of a Map.
auto SequenceableCategory::check_provided_data_type(const DataType& provided) const
    -> CompatibilityResult {
    if (!includes(provided.id())) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required category does not include the provided type kind");
    }
    if (element_ == nullptr) {
        return detail::compatible_result();
    }
    if (const auto* provided_list = dynamic_cast<const ListType*>(&provided)) {
        return check_element_constraint(*provided_list, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Sequenceable");
    }
    if (const auto* provided_sequence = dynamic_cast<const SequenceType*>(&provided)) {
        return check_element_constraint(*provided_sequence, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Sequenceable");
    }
    if (const auto* provided_set = dynamic_cast<const SetType*>(&provided)) {
        return check_element_constraint(*provided_set, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Sequenceable");
    }
    // Only Map remains after the member check above.
    const auto& provided_map = dynamic_cast<const MapType&>(provided);
    const auto value = provided_map.value_type();
    if (value == nullptr) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required element type is not specified in the provided type");
    }
    auto value_result = value->check_compatibility(*element_);
    if (value_result.compatible) {
        return value_result;
    }
    return detail::nested_position_result("value type", type_id_name(provided.id()),
                                          "Sequenceable", value_result.details);
}

// Category versus category requires member-set inclusion, and the element
// constraint applies to every provided type the category includes (FR-021, FR-023).
auto SequenceableCategory::check_provided_category(const DataTypeCategory& provided) const
    -> CompatibilityResult {
    if (!includes_all(provided)) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided category is not included in the required category");
    }
    if (element_ != nullptr) {
        // Collection and Sequenceable pass the member check above.
        if (const auto* provided_collection = dynamic_cast<const CollectionCategory*>(&provided)) {
            return check_element_constraint(*provided_collection, provided.describe(),
                                            type_id_name(provided.id()), *element_, describe(),
                                            "Sequenceable");
        }
        const auto& provided_sequenceable = dynamic_cast<const SequenceableCategory&>(provided);
        return check_element_constraint(provided_sequenceable, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Sequenceable");
    }
    return detail::compatible_result();
}

// FR-005 format: Sequenceable(element type: ...) with a None marker.
auto SequenceableCategory::build_description() const -> std::string {
    std::string text = "Sequenceable(element type: ";
    text += element_description(*this);
    text += ")";
    return text;
}

auto make_sequenceable(std::shared_ptr<const Type> element_type) -> std::shared_ptr<const Type> {
    return std::make_shared<const Type>(
        std::make_unique<const SequenceableCategory>(std::move(element_type)));
}

// Predefined unconstrained Sequenceable category.
auto sequenceable() -> std::shared_ptr<const Type> {
    static const auto predefined = make_sequenceable();
    return predefined;
}

}  // namespace data
