module;

#include <memory>
#include <string>

export module data.boolean_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/**
 * @brief Boolean data type: represents true or false, with no properties.
 */
export class BooleanType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Boolean;

    /// Create a boolean data type.
    BooleanType();

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;
};

/**
 * @brief Create a Boolean type.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_boolean() -> std::shared_ptr<const BooleanType>;

/// Predefined unconstrained Boolean.
export [[nodiscard]] auto boolean() -> std::shared_ptr<const BooleanType>;

}  // namespace data
