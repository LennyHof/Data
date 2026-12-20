module;

#include <compare>
#include <memory>
#include <variant>

export module data.float_accessor;

import data.accessor;
import data.accessor_id;
import data.data_type;
import data.float_type;
import data.float_adaptor;

namespace data {

/// Floating-point accessor with embedded or provider-backed storage.
export class Float final : public Accessor {
public:
    static constexpr AccessorId kAccessorId = AccessorId::Float;

    Float() = delete;
    explicit Float(double value);
    /**
     * @brief Create a zero value of an access-level float type.
     * @param type The exact float type to retain.
     * @throws std::invalid_argument When the type is not access level.
     */
    explicit Float(std::shared_ptr<const FloatType> type);
    Float(std::unique_ptr<FloatAdaptor> adaptor, std::shared_ptr<const FloatType> type);

    Float(const Float& other);
    Float(Float&& other) noexcept;
    auto operator=(const Float& other) -> Float&;
    auto operator=(Float&&) -> Float& = delete;

    [[nodiscard]] auto data_type() const -> std::shared_ptr<const DataType> override;
    [[nodiscard]] auto float_type() const -> std::shared_ptr<const FloatType>;
    void set(double value);
    [[nodiscard]] auto get() const -> double;

    [[nodiscard]] auto operator==(const Float& other) const -> bool;
    [[nodiscard]] auto operator<=>(const Float& other) const -> std::partial_ordering;

private:
    void validate(double value) const;

    std::shared_ptr<const FloatType> type_;
    std::variant<double, std::unique_ptr<FloatAdaptor>> storage_;
};

}  // namespace data
