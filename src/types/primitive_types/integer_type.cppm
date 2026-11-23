module;

#include <memory>
#include <optional>
#include <string>
#include <string_view>

export module data.integer_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.type;

namespace data {

/// Integer encoding property values.
export enum class IntegerEncoding { Signed, Unsigned };

/// Integer storage widths in bits.
export enum class IntegerStorage { B8, B16, B32, B64 };

/**
 * @brief Return the display name for an integer encoding.
 * @param encoding The encoding.
 * @return The name, for example "Signed".
 */
export [[nodiscard]] auto encoding_name(IntegerEncoding encoding) -> std::string_view;

/**
 * @brief Return the display name for an integer storage width.
 * @param storage The storage width.
 * @return The name, for example "32 bits".
 */
export [[nodiscard]] auto storage_name(IntegerStorage storage) -> std::string_view;

/**
 * @brief Integer data type with optional encoding and storage.
 */
export class IntegerType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Integer;

    /**
     * @brief Create an integer data type.
     * @param encoding Optional signed or unsigned encoding.
     * @param storage Optional storage width.
     */
    explicit IntegerType(std::optional<IntegerEncoding> encoding = {},
                         std::optional<IntegerStorage> storage = {});

    /// Return the optional encoding.
    [[nodiscard]] auto encoding() const -> std::optional<IntegerEncoding> { return encoding_; }

    /// Return the optional storage width.
    [[nodiscard]] auto storage() const -> std::optional<IntegerStorage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    [[nodiscard]] static auto compute_level(std::optional<IntegerEncoding> encoding,
                                            std::optional<IntegerStorage> storage) -> TypeLevel;

    std::optional<IntegerEncoding> encoding_;
    std::optional<IntegerStorage> storage_;
};

/**
 * @brief Create an Integer type.
 * @param encoding Optional signed or unsigned encoding.
 * @param storage Optional storage width.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_integer(std::optional<IntegerEncoding> encoding = {},
                                       std::optional<IntegerStorage> storage = {})
    -> std::shared_ptr<const IntegerType>;

/// Predefined unspecified Integer.
export [[nodiscard]] auto integer() -> std::shared_ptr<const IntegerType>;

/// Predefined signed 8-bit Integer.
export [[nodiscard]] auto int8() -> std::shared_ptr<const IntegerType>;

/// Predefined signed 16-bit Integer.
export [[nodiscard]] auto int16() -> std::shared_ptr<const IntegerType>;

/// Predefined signed 32-bit Integer.
export [[nodiscard]] auto int32() -> std::shared_ptr<const IntegerType>;

/// Predefined signed 64-bit Integer.
export [[nodiscard]] auto int64() -> std::shared_ptr<const IntegerType>;

/// Predefined unsigned 8-bit Integer.
export [[nodiscard]] auto uint8() -> std::shared_ptr<const IntegerType>;

/// Predefined unsigned 16-bit Integer.
export [[nodiscard]] auto uint16() -> std::shared_ptr<const IntegerType>;

/// Predefined unsigned 32-bit Integer.
export [[nodiscard]] auto uint32() -> std::shared_ptr<const IntegerType>;

/// Predefined unsigned 64-bit Integer.
export [[nodiscard]] auto uint64() -> std::shared_ptr<const IntegerType>;

}  // namespace data
