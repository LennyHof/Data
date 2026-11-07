module;

#include <array>
#include <memory>
#include <span>
#include <string>

export module data.numeric_category;

import data.type_id;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;

namespace data {

/**
 * @brief Numeric category: contains Integer and Float, with no properties.
 */
export class NumericCategory final : public DataTypeCategory {
public:
    /// Create a Numeric category.
    NumericCategory() : DataTypeCategory(TypeId::Numeric) {}

    [[nodiscard]] auto members() const -> std::span<const TypeId> override;

    [[nodiscard]] auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult override;

    [[nodiscard]] auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    static constexpr std::array<TypeId, 2> kMembers{TypeId::Integer, TypeId::Float};
};

/**
 * @brief Create a Numeric category type.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_numeric() -> std::shared_ptr<const Type>;

/// Predefined unspecified Numeric category.
export [[nodiscard]] auto numeric() -> std::shared_ptr<const Type>;

}  // namespace data
