module;

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

export module data.value;

import data.accessor;
import data.accessor_id;
import data.byte_string_accessor;
import data.data_type;
import data.data_type_for;
import data.int_accessor;
import data.uint_accessor;
import data.float_accessor;
import data.utf8_string_accessor;

namespace data {

/**
 * @brief A concrete accessor supported by Value.
 */
export template <typename T>
concept supported_value_accessor =
    std::derived_from<std::remove_cvref_t<T>, Accessor> &&
    (std::same_as<std::remove_cvref_t<T>, Int> ||
     std::same_as<std::remove_cvref_t<T>, UInt> ||
    std::same_as<std::remove_cvref_t<T>, Float> ||
    std::same_as<std::remove_cvref_t<T>, ByteString> ||
    std::same_as<std::remove_cvref_t<T>, Utf8String>);

/**
 * @brief An exclusive owner of one initialized supported accessor.
 */
export class Value final {
public:
    Value() = delete;

    Value(const Value& other);
    Value(Value&& other) noexcept;
    auto operator=(const Value& other) -> Value&;
    auto operator=(Value&&) -> Value& = delete;

    /**
     * @brief Move an initialized supported accessor into the value.
     * @param accessor The concrete accessor to transfer.
     */
    template <supported_value_accessor T>
        requires (!std::is_lvalue_reference_v<T> &&
                  !std::is_const_v<std::remove_reference_t<T>>)
    explicit Value(T&& accessor)
        : accessor_(std::make_unique<std::remove_cvref_t<T>>(
              std::forward<T>(accessor))) {}

    /**
     * @brief Create a zero value for an access-level data type.
     * @param type The exact data type to retain.
     * @throws std::invalid_argument When the type cannot select a supported accessor.
     */
    explicit Value(std::shared_ptr<const DataType> type);

    /**
     * @brief Create an independent predefined byte-string value.
     * @param value Exact bytes to copy into default-provider storage.
     */
    explicit Value(std::string_view value);

    /**
     * @brief Create an independent predefined UTF-8-string value.
     * @param value Exact UTF-8 code units to copy into default-provider storage.
     */
    explicit Value(std::u8string_view value);

    /**
     * @brief Create a value from a supported C++ numeric value.
     * @param value The exact numeric value to store.
     * @throws std::invalid_argument When concrete range or finite-value validation fails.
     */
    template <typename T>
        requires (supported_cpp_value<T> &&
                  !std::same_as<T, std::string_view> &&
                  !std::same_as<T, std::u8string_view>)
    explicit Value(T value) : Value(data_type_for<T>()) {
        switch (*data_type()->accessor_id()) {
            case AccessorId::Int:
                as<Int>().set(static_cast<std::int64_t>(value));
                break;
            case AccessorId::UInt:
                as<UInt>().set(static_cast<std::uint64_t>(value));
                break;
            case AccessorId::Float:
                as<Float>().set(static_cast<double>(value));
                break;
            default:
                throw std::invalid_argument("Unsupported mapped accessor.");
        }
    }

    /// Return the exact data type retained by the contained accessor.
    [[nodiscard]] auto data_type() const -> std::shared_ptr<const DataType>;

    /**
     * @brief Return mutable access to the contained concrete accessor.
     * @throws std::invalid_argument When the requested kind does not match.
     */
    template <supported_value_accessor T>
    [[nodiscard]] auto as() -> std::remove_cvref_t<T>& {
        using Concrete = std::remove_cvref_t<T>;
        const auto identifier = accessor_->data_type()->accessor_id();
        if (!identifier.has_value() || *identifier != Concrete::kAccessorId) {
            const auto contained = identifier.has_value()
                                       ? accessor_id_name(*identifier)
                                       : std::string_view{"None"};
            std::string message = "Value is a ";
            message += contained;
            message += ", not a ";
            message += accessor_id_name(Concrete::kAccessorId);
            message += ".";
            throw std::invalid_argument(message);
        }
        return static_cast<Concrete&>(*accessor_);
    }

    /**
     * @brief Return immutable access to the contained concrete accessor.
     * @throws std::invalid_argument When the requested kind does not match.
     */
    template <supported_value_accessor T>
    [[nodiscard]] auto as() const -> const std::remove_cvref_t<T>& {
        using Concrete = std::remove_cvref_t<T>;
        const auto identifier = accessor_->data_type()->accessor_id();
        if (!identifier.has_value() || *identifier != Concrete::kAccessorId) {
            const auto contained = identifier.has_value()
                                       ? accessor_id_name(*identifier)
                                       : std::string_view{"None"};
            std::string message = "Value is a ";
            message += contained;
            message += ", not a ";
            message += accessor_id_name(Concrete::kAccessorId);
            message += ".";
            throw std::invalid_argument(message);
        }
        return static_cast<const Concrete&>(*accessor_);
    }

private:
    std::unique_ptr<Accessor> accessor_;
};

}  // namespace data
