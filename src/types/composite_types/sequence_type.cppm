module;

#include <memory>
#include <string>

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
 *        with an optional element type and no storage property.
 */
export class SequenceType final : public CompositeType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Sequence;

    /**
     * @brief Create a sequence data type.
     * @param element_type Optional element type.
     */
    explicit SequenceType(std::shared_ptr<const Type> element_type = nullptr);

    /// Return the optional element type.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    [[nodiscard]] static auto compute_level(const std::shared_ptr<const Type>& element_type)
        -> TypeLevel;

    std::shared_ptr<const Type> element_;
};

/**
 * @brief Create a Sequence type.
 * @param element_type Optional element type.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_sequence(std::shared_ptr<const Type> element_type = nullptr)
    -> std::shared_ptr<const SequenceType>;

/// Predefined unspecified Sequence.
export [[nodiscard]] auto sequence() -> std::shared_ptr<const SequenceType>;

}  // namespace data
