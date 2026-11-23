module;

#include <memory>
#include <optional>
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

/// String encoding property values.
export enum class StringEncoding { Byte, Utf8 };

/**
 * @brief Return the display name for a string encoding.
 * @param encoding The encoding.
 * @return The name, for example "UTF-8".
 */
export [[nodiscard]] auto encoding_name(StringEncoding encoding) -> std::string_view;

/**
 * @brief String data type with optional encoding and storage.
 */
export class StringType final : public PrimitiveType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::String;

    /**
     * @brief Create a string data type.
     * @param encoding Optional Byte or UTF-8 encoding.
     * @param storage Optional storage descriptor.
     * @throws std::invalid_argument For UTF-8 encoding with Fixed Size storage.
     */
    explicit StringType(std::optional<StringEncoding> encoding = {},
                        std::optional<Storage> storage = {});

    /// Return the optional encoding.
    [[nodiscard]] auto encoding() const -> std::optional<StringEncoding> { return encoding_; }

    /// Return the optional storage descriptor.
    [[nodiscard]] auto storage() const -> std::optional<Storage> { return storage_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    [[nodiscard]] static auto compute_level(const std::optional<StringEncoding>& encoding,
                                            const std::optional<Storage>& storage) -> TypeLevel;

    std::optional<StringEncoding> encoding_;
    std::optional<Storage> storage_;
};

/**
 * @brief Create a String type.
 * @param encoding Optional Byte or UTF-8 encoding.
 * @param storage Optional storage descriptor.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For UTF-8 encoding with Fixed Size storage.
 */
export [[nodiscard]] auto make_string(std::optional<StringEncoding> encoding = {},
                                      std::optional<Storage> storage = {})
    -> std::shared_ptr<const StringType>;

/// Predefined unspecified String.
export [[nodiscard]] auto string() -> std::shared_ptr<const StringType>;

/// Predefined Byte-encoded, Variable Size String.
export [[nodiscard]] auto byte_string() -> std::shared_ptr<const StringType>;

/// Predefined UTF-8-encoded, Variable Size String.
export [[nodiscard]] auto utf8_string() -> std::shared_ptr<const StringType>;

}  // namespace data
