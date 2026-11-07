module;

#include <memory>
#include <span>
#include <string>
#include <utility>

module data.collection_category;

import data.type_id;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;
import data.list_type;
import data.detail;

namespace data {

CollectionCategory::CollectionCategory(std::shared_ptr<const Type> element_type)
    : DataTypeCategory(TypeId::Collection), element_(std::move(element_type)) {}

auto CollectionCategory::members() const -> std::span<const TypeId> { return kMembers; }

// A required Collection accepts a provided List that satisfies the element
// constraint, when one is specified (FR-025, FR-007).
auto CollectionCategory::check_provided_data_type(const DataType& provided) const
    -> CompatibilityResult {
    if (!includes(provided.id())) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the required category does not include the provided type kind");
    }
    if (element_ != nullptr) {
        // Only List is a member, so the provided data type is a List here.
        const auto& provided_list = dynamic_cast<const ListType&>(provided);
        return check_element_constraint(provided_list, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Collection");
    }
    return detail::compatible_result();
}

// Category versus category requires member-set inclusion, and the element
// constraint applies to every provided type the category includes (FR-025, FR-027).
auto CollectionCategory::check_provided_category(const DataTypeCategory& provided) const
    -> CompatibilityResult {
    if (!includes_all(provided)) {
        return detail::incompatible_result(
            provided.describe(), describe(),
            "the provided category is not included in the required category");
    }
    if (element_ != nullptr) {
        // Only Collection passes the member check above.
        const auto* provided_collection = dynamic_cast<const CollectionCategory*>(&provided);
        if (provided_collection == nullptr) {
            return detail::incompatible_result(
                provided.describe(), describe(),
                "the required element type is not specified in the provided type");
        }
        return check_element_constraint(*provided_collection, provided.describe(),
                                        type_id_name(provided.id()), *element_, describe(),
                                        "Collection");
    }
    return detail::compatible_result();
}

// FR-005 format: Collection(element type: ...) with a None marker.
auto CollectionCategory::build_description() const -> std::string {
    std::string text = "Collection(element type: ";
    text += element_description(*this);
    text += ")";
    return text;
}

auto make_collection(std::shared_ptr<const Type> element_type) -> std::shared_ptr<const Type> {
    return std::make_shared<const Type>(
        std::make_unique<const CollectionCategory>(std::move(element_type)));
}

// Predefined unconstrained Collection category (FR-025).
auto collection() -> std::shared_ptr<const Type> {
    static const auto predefined = make_collection();
    return predefined;
}

}  // namespace data
