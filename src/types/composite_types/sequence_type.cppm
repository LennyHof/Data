module;

#include <memory>
#include <string>
#include <utility>

export module data.sequence_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.composite_type;
import data.type;

namespace data {

/**
 * @brief Sequence data type: values are produced in order rather than stored,
 *        with an optional element type and no storage property (FR-019).
 */
export class SequenceType final : public CompositeType {
public:
    /**
     * @brief Create a sequence data type.
     * @param element_type Optional element type.
     */
    explicit SequenceType(std::shared_ptr<const Type> element_type = nullptr)
        : CompositeType(TypeId::Sequence, compute_level(element_type)),
          element_(std::move(element_type)) {}

    /// Return the optional element type.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override {
        const auto* provided_sequence = dynamic_cast<const SequenceType*>(&provided);
        if (provided_sequence == nullptr) {
            return kind_mismatch_result(provided, *this);
        }
        if (element_ != nullptr) {
            // An unconstrained required Sequence accepts any Sequence (FR-019).
            return check_element_constraint(*provided_sequence, provided.describe(), "Sequence",
                                            *element_, describe(), "Sequence");
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "Sequence(element type: ";
        text += element_ != nullptr ? element_->describe() : std::string{"None"};
        text += ")";
        return text;
    }

    // Access requires an Access-level element type (FR-023).
    [[nodiscard]] static auto compute_level(const std::shared_ptr<const Type>& element_type)
        -> TypeLevel {
        return element_type != nullptr && element_type->level() == TypeLevel::Access
                   ? TypeLevel::Access
                   : TypeLevel::Compare;
    }

    std::shared_ptr<const Type> element_;
};

/**
 * @brief Create a Sequence type.
 * @param element_type Optional element type.
 */
export [[nodiscard]] auto make_sequence(std::shared_ptr<const Type> element_type = nullptr)
    -> Type {
    return Type(std::make_shared<const SequenceType>(std::move(element_type)));
}

/// Predefined unspecified Sequence (FR-020).
export [[nodiscard]] auto sequence() -> const Type& {
    static const Type predefined = make_sequence();
    return predefined;
}

}  // namespace data
