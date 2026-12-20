module;

#include <compare>
#include <cstdint>
#include <memory>
#include <variant>

export module data.int_accessor;

import data.accessor;
import data.accessor_id;
import data.data_type;
import data.integer_type;
import data.int_adaptor;

namespace data {

/// Signed integer accessor with embedded or provider-backed storage.
export class Int final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Int;

    Int() = delete;
    explicit Int(std::int64_t value);
    /**
     * @brief Create a zero value of an access-level integer type.
     * @param type The exact signed integer type to retain.
     * @throws std::invalid_argument When the type is not access level or signed.
     */
    explicit Int(std::shared_ptr<const IntegerType> type);
    Int(std::unique_ptr<IntAdaptor> adaptor, std::shared_ptr<const IntegerType> type);

    Int(const Int& other);
    Int(Int&& other) noexcept;
    auto operator=(const Int& other) -> Int&;
    auto operator=(Int&&) -> Int& = delete;

    [[nodiscard]] auto data_type() const -> std::shared_ptr<const DataType> override;
    [[nodiscard]] auto integer_type() const -> std::shared_ptr<const IntegerType>;
    void set(std::int64_t value);
    [[nodiscard]] auto get() const -> std::int64_t;

    [[nodiscard]] auto operator==(const Int& other) const -> bool;
    [[nodiscard]] auto operator<=>(const Int& other) const -> std::strong_ordering;

private:
    void validate(std::int64_t value) const;

    std::shared_ptr<const IntegerType> type_;
    std::variant<std::int64_t, std::unique_ptr<IntAdaptor>> storage_;
};

}  // namespace data
