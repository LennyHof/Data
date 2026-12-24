module;

#include <compare>
#include <memory>
#include <string_view>

export module data.byte_string_accessor;

import data.accessor;
import data.accessor_id;
import data.byte_string_adaptor;
import data.data_type;
import data.string_type;

namespace data {

/**
 * @brief Access an access-level byte string through owned provider storage.
 *
 * Views returned by get are borrowed from the adaptor and may be invalidated
 * by a later update or adaptor destruction.
 */
export class ByteString final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::ByteString;

    ByteString() = delete;

    /**
     * @brief Create a byte string with default-provider storage.
     * @throws std::invalid_argument When the type is invalid.
     */
    explicit ByteString(std::shared_ptr<const StringType> type);

    /**
     * @brief Create a byte string with exclusive provider storage.
     * @throws std::invalid_argument When the type or adaptor is invalid.
     */
    ByteString(std::unique_ptr<ByteStringAdaptor> adaptor,
               std::shared_ptr<const StringType> type);

    ByteString(const ByteString& other);
    ByteString(ByteString&& other) noexcept;
    auto operator=(const ByteString& other) -> ByteString&;
    auto operator=(ByteString&&) -> ByteString& = delete;

    [[nodiscard]] auto data_type() const
        -> std::shared_ptr<const DataType> override;
    [[nodiscard]] auto string_type() const
        -> std::shared_ptr<const StringType>;

    /**
     * @brief Store exact bytes after read-only and fixed-bound validation.
     * @throws std::invalid_argument When updates are prohibited or out of bounds.
     */
    void set(std::string_view value);

    /**
     * @brief Read the current exact bytes with one adaptor delegation.
     * @return A borrowed view whose lifetime is controlled by the adaptor.
     * @throws Propagates provider failures unchanged.
     */
    [[nodiscard]] auto get() const -> std::string_view;

    [[nodiscard]] auto operator==(const ByteString& other) const -> bool;
    [[nodiscard]] auto operator<=>(const ByteString& other) const
        -> std::strong_ordering;

private:
    void validate_type() const;
    void validate_length(std::size_t length) const;

    std::shared_ptr<const StringType> type_;
    std::unique_ptr<ByteStringAdaptor> adaptor_;
};

}  // namespace data
