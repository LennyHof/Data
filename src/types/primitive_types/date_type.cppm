module;

#include <memory>
#include <string>

export module data.date_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/**
 * @brief Date data type: represents a calendar date, with no properties.
 */
export class DateType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Date;

    /// Create a date data type.
    DateType();

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;
};

/**
 * @brief Create a Date type.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_date() -> std::shared_ptr<const DateType>;

/// Predefined unconstrained Date.
export [[nodiscard]] auto date() -> std::shared_ptr<const DateType>;

}  // namespace data
