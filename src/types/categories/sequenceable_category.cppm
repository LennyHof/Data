module;

#include <array>
#include <memory>
#include <span>
#include <string>
#include <utility>

export module data.sequenceable_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;
import data.list_type;
import data.sequence_type;
import data.collection_category;

namespace data {

/**
 * @brief Sequenceable category: contains List and Sequence, with an optional
 *        element-type constraint (FR-026).
 */
export class SequenceableCategory final : public DataTypeCategory {
public:
    /**
     * @brief Create a Sequenceable category.
     * @param element_type Optional required element type constraint.
     */
    explicit SequenceableCategory(std::shared_ptr<const Type> element_type = nullptr)
        : DataTypeCategory(TypeId::Sequenceable), element_(std::move(element_type)) {}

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
            if (const auto* provided_list = dynamic_cast<const ListType*>(&provided)) {
                return check_element_constraint(*provided_list, provided.describe(),
                                                short_name(provided.id()), *element_, describe(),
                                                "Sequenceable");
            }
            const auto& provided_sequence = dynamic_cast<const SequenceType&>(provided);
            return check_element_constraint(provided_sequence, provided.describe(),
                                            short_name(provided.id()), *element_, describe(),
                                            "Sequenceable");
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
            // Collection and Sequenceable pass the member check above.
            if (const auto* provided_collection =
                    dynamic_cast<const CollectionCategory*>(&provided)) {
                return check_element_constraint(*provided_collection, provided.describe(),
                                                short_name(provided.id()), *element_, describe(),
                                                "Sequenceable");
            }
            const auto& provided_sequenceable =
                dynamic_cast<const SequenceableCategory&>(provided);
            return check_element_constraint(provided_sequenceable, provided.describe(),
                                            short_name(provided.id()), *element_, describe(),
                                            "Sequenceable");
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "Sequenceable(element type: ";
        text += element_ != nullptr ? element_->describe() : std::string{"None"};
        text += ")";
        return text;
    }

    static constexpr std::array<TypeId, 2> kMembers{TypeId::List, TypeId::Sequence};

    std::shared_ptr<const Type> element_;
};

/**
 * @brief Create a Sequenceable category type.
 * @param element_type Optional required element type constraint.
 */
export [[nodiscard]] auto make_sequenceable(std::shared_ptr<const Type> element_type = nullptr)
    -> Type {
    return Type(std::make_shared<const SequenceableCategory>(std::move(element_type)));
}

/// Predefined unconstrained Sequenceable category (FR-026).
export [[nodiscard]] auto sequenceable() -> const Type& {
    static const Type predefined = make_sequenceable();
    return predefined;
}

}  // namespace data
