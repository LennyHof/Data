module;

#include <array>
#include <memory>
#include <span>
#include <string>

export module data.numeric_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;

namespace data {

/**
 * @brief Numeric category: contains Integer and Float, with no properties (FR-024).
 */
export class NumericCategory final : public DataTypeCategory {
public:
    NumericCategory() : DataTypeCategory(TypeId::Numeric) {}

    [[nodiscard]] auto members() const -> std::span<const TypeId> override { return kMembers; }

    [[nodiscard]] auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult override {
        if (!includes(provided.id())) {
            return incompatible_result(
                provided.describe(), describe(),
                "the required category does not include the provided type kind");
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
        return compatible_result();
    }

private:
    // Numeric has no properties and renders as its short name alone (FR-005).
    [[nodiscard]] auto build_description() const -> std::string override { return "Numeric"; }

    static constexpr std::array<TypeId, 2> kMembers{TypeId::Integer, TypeId::Float};
};

/**
 * @brief Create a Numeric category type.
 */
export [[nodiscard]] auto make_numeric() -> Type {
    return Type(std::make_shared<const NumericCategory>());
}

/// Predefined unspecified Numeric category (FR-024).
export [[nodiscard]] auto numeric() -> const Type& {
    static const Type predefined = make_numeric();
    return predefined;
}

}  // namespace data
