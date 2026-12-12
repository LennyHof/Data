module;

#include <compare>
#include <cstdint>
#include <memory>
#include <variant>

export module data.uint_accessor;

import data.accessor;
import data.data_type;
import data.integer_type;
import data.uint_adaptor;

namespace data {

/// Unsigned integer accessor with embedded or provider-backed storage.
export class UInt final : public Accessor {
public:
    UInt() = delete;
    explicit UInt(std::uint64_t value);
    UInt(std::unique_ptr<UIntAdaptor> adaptor, std::shared_ptr<const IntegerType> type);

    UInt(const UInt& other);
    UInt(UInt&& other) noexcept;
    auto operator=(const UInt& other) -> UInt&;
    auto operator=(UInt&&) -> UInt& = delete;

    [[nodiscard]] auto data_type() const -> std::shared_ptr<const DataType> override;
    [[nodiscard]] auto integer_type() const -> std::shared_ptr<const IntegerType>;
    void set(std::uint64_t value);
    [[nodiscard]] auto get() const -> std::uint64_t;

    [[nodiscard]] auto operator==(const UInt& other) const -> bool;
    [[nodiscard]] auto operator<=>(const UInt& other) const -> std::strong_ordering;

private:
    void validate(std::uint64_t value) const;

    std::shared_ptr<const IntegerType> type_;
    std::variant<std::uint64_t, std::unique_ptr<UIntAdaptor>> storage_;
};

}  // namespace data
