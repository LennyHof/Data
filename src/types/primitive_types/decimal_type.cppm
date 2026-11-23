module;

#include <memory>
#include <optional>
#include <string>

export module data.decimal_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/**
 * @brief Decimal data type with optional precision and scale.
 *
 * Precision is the total digit count (1..65). Scale is the fraction digit
 * count. Precision without scale normalizes to scale zero, so after
 * construction precision and scale are both defined or both undefined.
 */
export class DecimalType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Decimal;

    /// The largest supported precision.
    static constexpr unsigned int kMaxPrecision = 65;

    /**
     * @brief Create a decimal data type.
     * @param precision Optional total digit count, 1..65.
     * @param scale Optional fraction digit count; requires a precision and
     *        must not exceed it.
     * @throws std::invalid_argument For each invalid definition, with the
     *         mandated diagnostic.
     */
    explicit DecimalType(std::optional<unsigned int> precision = {},
                         std::optional<unsigned int> scale = {});

    /// Return the optional precision.
    [[nodiscard]] auto precision() const -> std::optional<unsigned int> { return precision_; }

    /// Return the optional scale; zero when only precision was specified.
    [[nodiscard]] auto scale() const -> std::optional<unsigned int> { return scale_; }

    /// Return precision minus scale, when both are defined.
    [[nodiscard]] auto integer_digits() const -> std::optional<unsigned int> {
        return integer_digits_;
    }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::optional<unsigned int> precision_;
    std::optional<unsigned int> scale_;
    std::optional<unsigned int> integer_digits_;
};

/**
 * @brief Create a Decimal type.
 * @param precision Optional total digit count, 1..65.
 * @param scale Optional fraction digit count; requires a precision and must
 *        not exceed it.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For each invalid definition, with the
 *         mandated diagnostic.
 */
export [[nodiscard]] auto make_decimal(std::optional<unsigned int> precision = {},
                                       std::optional<unsigned int> scale = {})
    -> std::shared_ptr<const DecimalType>;

/// Predefined unconstrained Decimal.
export [[nodiscard]] auto decimal() -> std::shared_ptr<const DecimalType>;

}  // namespace data
