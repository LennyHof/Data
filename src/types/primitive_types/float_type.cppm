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

/// Float storage widths in bits (FR-010).
export enum class FloatStorage { B32, B64 };

/**
 * @brief Return the display name for a float storage width.
 */
export [[nodiscard]] constexpr auto storage_name(FloatStorage storage) -> std::string_view {
    return storage == FloatStorage::B32 ? "32 bits" : "64 bits";
}

/**
 * @brief Float data type with optional storage (FR-010).
 */
export class FloatType final : public PrimitiveType {
public:
    /**
     * @brief Create a float data type.
     * @param storage Optional storage width.
     */
    explicit FloatType(std::optional<FloatStorage> storage = {})
        : PrimitiveType(TypeId::Float, compute_level(storage)), storage_(storage) {}

    /// Return the optional storage width.
    [[nodiscard]] auto storage() const -> std::optional<FloatStorage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override {
        const auto* provided_float = dynamic_cast<const FloatType*>(&provided);
        if (provided_float == nullptr) {
            return kind_mismatch_result(provided, *this);
        }
        if (storage_.has_value()) {
            if (!provided_float->storage_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required storage is not specified in the provided type");
            }
            if (*provided_float->storage_ > *storage_) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the provided storage is larger than the required storage");
            }
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "Float(storage: ";
        text += storage_.has_value() ? storage_name(*storage_) : std::string_view{"None"};
        text += ")";
        return text;
    }

    // Access requires storage (FR-022).
    [[nodiscard]] static auto compute_level(std::optional<FloatStorage> storage) -> TypeLevel {
        return storage.has_value() ? TypeLevel::Access : TypeLevel::Compare;
    }

    std::optional<FloatStorage> storage_;
};

/**
 * @brief Create a Float type.
 * @param storage Optional storage width.
 */
export [[nodiscard]] auto make_float(std::optional<FloatStorage> storage = {}) -> Type {
    return Type(std::make_shared<const FloatType>(storage));
}

/// Predefined unspecified Float (FR-013).
export [[nodiscard]] auto floating() -> const Type& {
    static const Type predefined = make_float();
    return predefined;
}

/// Predefined 32-bit Float (FR-013).
export [[nodiscard]] auto float32() -> const Type& {
    static const Type predefined = make_float(FloatStorage::B32);
    return predefined;
}

/// Predefined 64-bit Float (FR-013).
export [[nodiscard]] auto float64() -> const Type& {
    static const Type predefined = make_float(FloatStorage::B64);
    return predefined;
}

}  // namespace data
