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
import data.collection_category;
import data.detail;

namespace data {

SequenceableCategory::SequenceableCategory(std::shared_ptr<const Type> element_type)
    : DataTypeCategory(TypeId::Sequenceable), element_(std::move(element_type)) {}

auto SequenceableCategory::members() const -> std::span<const TypeId> { return kMembers; }

// A required Sequenceable accepts a provided List or Sequence that satisfies
// the element constraint, when one is specified (FR-026, FR-007).
auto SequenceableCategory::check_provided_data_type(const DataType& provided) const
    -> CompatibilityResult {
    if (!includes(provided.id())) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required category does not include the provided type kind");
    }
    if (element_ != nullptr) {
        // The members are List and Sequence, so the provided type is one of them.
        if (const auto* provided_list = dynamic_cast<const ListType*>(&provided)) {
            return check_element_constraint(*provided_list, provided.describe(),
                                            type_id_name(provided.id()), *element_, describe(),
                                            "Sequenceable");
        }
        const auto& provided_sequence = dynamic_cast<const SequenceType&>(provided);
        return check_element_constraint(provided_sequence, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Sequenceable");
    }
    return detail::compatible_result();
}

// Category versus category requires member-set inclusion, and the element
// constraint applies to every provided type the category includes (FR-026, FR-027).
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

// Predefined unconstrained Sequenceable category (FR-026).
auto sequenceable() -> std::shared_ptr<const Type> {
    static const auto predefined = make_sequenceable();
    return predefined;
}

}  // namespace data
