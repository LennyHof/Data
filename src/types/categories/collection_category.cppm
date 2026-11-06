module;

#include <array>
#include <memory>
#include <span>
#include <string>
#include <utility>

export module data.collection_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;
import data.list_type;

namespace data {

/**
 * @brief Collection category: contains List, with an optional element-type
 *        constraint (FR-025).
 */
export class CollectionCategory final : public DataTypeCategory {
public:
    /**
     * @brief Create a Collection category.
     * @param element_type Optional required element type constraint.
     */
    explicit CollectionCategory(std::shared_ptr<const Type> element_type = nullptr)
        : DataTypeCategory(TypeId::Collection), element_(std::move(element_type)) {}

    /// Return the optional element type constraint.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    [[nodiscard]] auto members() const -> std::span<const TypeId> override { return kMembers; }

    [[nodiscard]] auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult override {
        if (!includes(provided.id())) {
            return incompatible_result(
                provided.describe(), describe(),
                "the required category does not include the provided type kind");
        }
        if (element_ != nullptr) {
            // Only List is a member, so the provided data type is a List here.
            const auto& provided_list = dynamic_cast<const ListType&>(provided);
            return check_element_constraint(provided_list, provided.describe(),
                                            short_name(provided.id()), *element_, describe(),
                                            "Collection");
        }
        return compatible_result();
    }

    [[nodiscard]] auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult override {
        if (!includes_all(provided)) {
            return incompatible_result(
                provided.describe(), describe(),
                "the provided category is not included in the required category");
        }
        if (element_ != nullptr) {
            // Only Collection passes the member check above.
            const auto* provided_collection = dynamic_cast<const CollectionCategory*>(&provided);
            if (provided_collection == nullptr) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required element type is not specified in the provided type");
            }
            return check_element_constraint(*provided_collection, provided.describe(),
                                            short_name(provided.id()), *element_, describe(),
                                            "Collection");
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "Collection(element type: ";
        text += element_ != nullptr ? element_->describe() : std::string{"None"};
        text += ")";
        return text;
    }

    static constexpr std::array<TypeId, 1> kMembers{TypeId::List};

    std::shared_ptr<const Type> element_;
};

/**
 * @brief Create a Collection category type.
 * @param element_type Optional required element type constraint.
 */
export [[nodiscard]] auto make_collection(std::shared_ptr<const Type> element_type = nullptr)
    -> Type {
    return Type(std::make_shared<const CollectionCategory>(std::move(element_type)));
}

/// Predefined unconstrained Collection category (FR-025).
export [[nodiscard]] auto collection() -> const Type& {
    static const Type predefined = make_collection();
    return predefined;
}

}  // namespace data
