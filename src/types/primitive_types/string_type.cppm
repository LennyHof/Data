module;

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

export module data.string_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.primitive_type;
import data.storage;
import data.type;

namespace data {

/// String encoding property values (FR-011).
export enum class StringEncoding { Byte, Utf8 };

/**
 * @brief Return the display name for a string encoding.
 */
export [[nodiscard]] constexpr auto encoding_name(StringEncoding encoding) -> std::string_view {
    return encoding == StringEncoding::Byte ? "Byte" : "UTF-8";
}

/**
 * @brief String data type with optional encoding and storage (FR-011).
 */
export class StringType final : public PrimitiveType {
public:
    /**
     * @brief Create a string data type.
     * @param encoding Optional Byte or UTF-8 encoding.
     * @param storage Optional storage descriptor.
     * @throws std::invalid_argument For UTF-8 encoding with Fixed Size storage (FR-012).
     */
    explicit StringType(std::optional<StringEncoding> encoding = {},
                        std::optional<Storage> storage = {})
        : PrimitiveType(TypeId::String, compute_level(encoding, storage)),
          encoding_(encoding),
          storage_(storage) {
        if (encoding_ == StringEncoding::Utf8 && storage_.has_value() &&
            storage_->mode() == Storage::Mode::FixedSize) {
            throw std::invalid_argument("Fixed-sized storage is unavailable for UTF-8 strings");
        }
    }

    /// Return the optional encoding.
    [[nodiscard]] auto encoding() const -> std::optional<StringEncoding> { return encoding_; }

    /// Return the optional storage descriptor.
    [[nodiscard]] auto storage() const -> std::optional<Storage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override {
        const auto* provided_string = dynamic_cast<const StringType*>(&provided);
        if (provided_string == nullptr) {
            return kind_mismatch_result(provided, *this);
        }
        if (encoding_.has_value()) {
            if (!provided_string->encoding_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required encoding is not specified in the provided type");
            }
            if (*provided_string->encoding_ != *encoding_) {
                return incompatible_result(provided.describe(), describe(),
                                           "the encodings do not match");
            }
        }
        if (storage_.has_value()) {
            if (!provided_string->storage_.has_value()) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the required storage is not specified in the provided type");
            }
            if (!(*provided_string->storage_ == *storage_)) {
                return incompatible_result(
                    provided.describe(), describe(),
                    "the storage modes or their size or capacity values do not match");
            }
        }
        return compatible_result();
    }

private:
    [[nodiscard]] auto build_description() const -> std::string override {
        std::string text = "String(encoding: ";
        text += encoding_.has_value() ? encoding_name(*encoding_) : std::string_view{"None"};
        text += ", storage: ";
        text += storage_.has_value() ? storage_->describe() : std::string{"None"};
        text += ")";
        return text;
    }

    // Access requires both properties (FR-022).
    [[nodiscard]] static auto compute_level(const std::optional<StringEncoding>& encoding,
                                            const std::optional<Storage>& storage) -> TypeLevel {
        return encoding.has_value() && storage.has_value() ? TypeLevel::Access
                                                           : TypeLevel::Compare;
    }

    std::optional<StringEncoding> encoding_;
    std::optional<Storage> storage_;
};

/**
 * @brief Create a String type.
 * @param encoding Optional Byte or UTF-8 encoding.
 * @param storage Optional storage descriptor.
 * @throws std::invalid_argument For UTF-8 encoding with Fixed Size storage (FR-012).
 */
export [[nodiscard]] auto make_string(std::optional<StringEncoding> encoding = {},
                                      std::optional<Storage> storage = {}) -> Type {
    return Type(std::make_shared<const StringType>(encoding, storage));
}

/// Predefined unspecified String (FR-013).
export [[nodiscard]] auto string() -> const Type& {
    static const Type predefined = make_string();
    return predefined;
}

/// Predefined Byte-encoded, Variable Size String (FR-013).
export [[nodiscard]] auto byte_string() -> const Type& {
    static const Type predefined =
        make_string(StringEncoding::Byte, Storage(Storage::Mode::VariableSize));
    return predefined;
}

/// Predefined UTF-8-encoded, Variable Size String (FR-013).
export [[nodiscard]] auto utf8_string() -> const Type& {
    static const Type predefined =
        make_string(StringEncoding::Utf8, Storage(Storage::Mode::VariableSize));
    return predefined;
}

}  // namespace data
