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

/// Integer encoding property values (FR-009).
export enum class IntegerEncoding { Signed, Unsigned };

/// Integer storage widths in bits (FR-009).
export enum class IntegerStorage { B8, B16, B32, B64 };

/**
 * @brief Return the display name for an integer encoding.
 */
export [[nodiscard]] constexpr auto encoding_name(IntegerEncoding encoding) -> std::string_view {
    return encoding == IntegerEncoding::Signed ? "Signed" : "Unsigned";
}

/**
 * @brief Return the display name for an integer storage width.
 */
export [[nodiscard]] constexpr auto storage_name(IntegerStorage storage) -> std::string_view {
    switch (storage) {
        case IntegerStorage::B8: return "8 bits";
        case IntegerStorage::B16: return "16 bits";
        case IntegerStorage::B32: return "32 bits";
        case IntegerStorage::B64: return "64 bits";
    }
    return "Unknown";
}

/**
 * @brief Integer data type with optional encoding and storage (FR-009).
 */
export class IntegerType final : public PrimitiveType {
public:
    /**
     * @brief Create an integer data type.
     * @param encoding Optional signed or unsigned encoding.
     * @param storage Optional storage width.
     */
    explicit IntegerType(std::optional<IntegerEncoding> encoding = {},
                         std::optional<IntegerStorage> storage = {})
        : PrimitiveType(TypeId::Integer, compute_level(encoding, storage)),
          encoding_(encoding),
          storage_(storage) {}

    /// Return the optional encoding.
    [[nodiscard]] auto encoding() const -> std::optional<IntegerEncoding> { return encoding_; }

    /// Return the optional storage width.
    [[nodiscard]] auto storage() const -> std::optional<IntegerStorage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override {
        const auto* provided_integer = dynamic_cast<const IntegerType*>(&provided);
        if (provided_integer == nullptr) {
            return kind_mismatch_result(provided, *this);
        }
        if (encoding_.has_value()) {
            if (!provided_integer->encoding_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required encoding is not specified in the provided type");
            }
            if (*provided_integer->encoding_ != *encoding_) {
                return incompatible_result(provided.describe(), describe(),
                                           "the encodings do not match");
            }
        }
        if (storage_.has_value()) {
            if (!provided_integer->storage_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required storage is not specified in the provided type");
            }
            if (*provided_integer->storage_ > *storage_) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the provided storage is larger than the required storage");
            }
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "Integer(encoding: ";
        text += encoding_.has_value() ? encoding_name(*encoding_) : std::string_view{"None"};
        text += ", storage: ";
        text += storage_.has_value() ? storage_name(*storage_) : std::string_view{"None"};
        text += ")";
        return text;
    }

    // Access requires both properties (FR-022).
    [[nodiscard]] static auto compute_level(std::optional<IntegerEncoding> encoding,
                                            std::optional<IntegerStorage> storage) -> TypeLevel {
        return encoding.has_value() && storage.has_value() ? TypeLevel::Access
                                                           : TypeLevel::Compare;
    }

    std::optional<IntegerEncoding> encoding_;
    std::optional<IntegerStorage> storage_;
};

/**
 * @brief Create an Integer type.
 * @param encoding Optional signed or unsigned encoding.
 * @param storage Optional storage width.
 */
export [[nodiscard]] auto make_integer(std::optional<IntegerEncoding> encoding = {},
                                       std::optional<IntegerStorage> storage = {}) -> Type {
    return Type(std::make_shared<const IntegerType>(encoding, storage));
}

/// Predefined unspecified Integer (FR-013).
export [[nodiscard]] auto integer() -> const Type& {
    static const Type predefined = make_integer();
    return predefined;
}

/// Predefined signed 8-bit Integer (FR-013).
export [[nodiscard]] auto int8() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B8);
    return predefined;
}

/// Predefined signed 16-bit Integer (FR-013).
export [[nodiscard]] auto int16() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B16);
    return predefined;
}

/// Predefined signed 32-bit Integer (FR-013).
export [[nodiscard]] auto int32() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B32);
    return predefined;
}

/// Predefined signed 64-bit Integer (FR-013).
export [[nodiscard]] auto int64() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Signed, IntegerStorage::B64);
    return predefined;
}

/// Predefined unsigned 8-bit Integer (FR-013).
export [[nodiscard]] auto uint8() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B8);
    return predefined;
}

/// Predefined unsigned 16-bit Integer (FR-013).
export [[nodiscard]] auto uint16() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B16);
    return predefined;
}

/// Predefined unsigned 32-bit Integer (FR-013).
export [[nodiscard]] auto uint32() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B32);
    return predefined;
}

/// Predefined unsigned 64-bit Integer (FR-013).
export [[nodiscard]] auto uint64() -> const Type& {
    static const Type predefined = make_integer(IntegerEncoding::Unsigned, IntegerStorage::B64);
    return predefined;
}

}  // namespace data
