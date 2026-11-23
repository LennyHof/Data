module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

export module data.float_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/// Float storage widths in bits.
export enum class FloatStorage { B32, B64 };

/**
 * @brief Return the display name for a float storage width.
 * @param storage The storage width.
 * @return The name, for example "32 bits".
 */
export [[nodiscard]] auto storage_name(FloatStorage storage) -> std::string_view;

/**
 * @brief Float data type with optional storage.
 */
export class FloatType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Float;

    /**
     * @brief Create a float data type.
     * @param storage Optional storage width.
     */
    explicit FloatType(std::optional<FloatStorage> storage = {});

    /// Return the optional storage width.
    [[nodiscard]] auto storage() const -> std::optional<FloatStorage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    [[nodiscard]] static auto compute_level(std::optional<FloatStorage> storage) -> TypeLevel;

    std::optional<FloatStorage> storage_;
};

/**
 * @brief Create a Float type.
 * @param storage Optional storage width.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_float(std::optional<FloatStorage> storage = {})
    -> std::shared_ptr<const FloatType>;

/// Predefined unspecified Float.
export [[nodiscard]] auto floating() -> std::shared_ptr<const FloatType>;

/// Predefined 32-bit Float.
export [[nodiscard]] auto float32() -> std::shared_ptr<const FloatType>;

/// Predefined 64-bit Float.
export [[nodiscard]] auto float64() -> std::shared_ptr<const FloatType>;

}  // namespace data
