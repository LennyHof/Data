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
 * @brief Numeric category: contains Integer, Float, and Decimal, with no
 *        properties.
 */
export class NumericCategory final : public DataTypeCategory {
public:
    /// Stable identifier of this concrete category; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Numeric;

    /// Create a Numeric category. Numeric values are comparable.
    NumericCategory() : DataTypeCategory(kTypeId, /*values_comparable=*/true) {}

    [[nodiscard]] auto members() const -> std::span<const TypeId> override;

    [[nodiscard]] auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult override;

    [[nodiscard]] auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    static constexpr std::array<TypeId, 3> kMembers{TypeId::Integer, TypeId::Float,
                                                    TypeId::Decimal};
};

/**
 * @brief Create a Numeric category type.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_numeric() -> std::shared_ptr<const NumericCategory>;

/// Predefined unspecified Numeric category.
export [[nodiscard]] auto numeric() -> std::shared_ptr<const NumericCategory>;

}  // namespace data
