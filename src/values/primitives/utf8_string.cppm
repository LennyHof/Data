module;

#include <compare>
#include <memory>
#include <string_view>

export module data.utf8_string_accessor;

import data.accessor;
import data.accessor_id;
import data.data_type;
import data.string_type;
import data.utf8_string_adaptor;

namespace data {

/**
 * @brief Access an access-level UTF-8 string through owned provider storage.
 *
 * Views returned by get are borrowed from the adaptor and may be invalidated
 * by a later update or adaptor destruction.
 */
export class Utf8String final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Utf8String;

    Utf8String() = delete;

    /**
     * @brief Create a UTF-8 string with default-provider storage.
     * @throws std::invalid_argument When the type is invalid.
     */
    explicit Utf8String(std::shared_ptr<const StringType> type);

    /**
     * @brief Create a UTF-8 string with exclusive provider storage.
     * @throws std::invalid_argument When the type or adaptor is invalid.
     */
    Utf8String(std::unique_ptr<Utf8StringAdaptor> adaptor,
               std::shared_ptr<const StringType> type);

    Utf8String(const Utf8String& other);
    Utf8String(Utf8String&& other) noexcept;
    auto operator=(const Utf8String& other) -> Utf8String&;
    auto operator=(Utf8String&&) -> Utf8String& = delete;

    [[nodiscard]] auto data_type() const
        -> std::shared_ptr<const DataType> override;
    [[nodiscard]] auto string_type() const
        -> std::shared_ptr<const StringType>;

    /**
     * @brief Store exact UTF-8 code units after read-only and fixed-bound validation.
     * @throws std::invalid_argument When updates are prohibited or out of bounds.
     */
    void set(std::u8string_view value);

    /**
     * @brief Read the current exact UTF-8 code units with one adaptor delegation.
     * @return A borrowed view whose lifetime is controlled by the adaptor.
     * @throws Propagates provider failures unchanged.
     */
    [[nodiscard]] auto get() const -> std::u8string_view;

    [[nodiscard]] auto operator==(const Utf8String& other) const -> bool;
    [[nodiscard]] auto operator<=>(const Utf8String& other) const
        -> std::strong_ordering;

private:
    void validate_type() const;
    void validate_length(std::size_t length) const;

    std::shared_ptr<const StringType> type_;
    std::unique_ptr<Utf8StringAdaptor> adaptor_;
};

}  // namespace data
