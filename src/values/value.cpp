module;

#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

module data.value;

import data.accessor_id;
import data.float_type;
import data.integer_type;
import data.string_type;
import data.type_level;

namespace data {
namespace {

[[nodiscard]] auto make_accessor(std::shared_ptr<const DataType> type)
    -> std::unique_ptr<Accessor> {
    if (type == nullptr || type->level() != TypeLevel::Access) {
        throw std::invalid_argument("Value type must be access level.");
    }

    const auto identifier = type->accessor_id();
    if (!identifier.has_value()) {
        throw std::invalid_argument("Value type must have an accessor identifier.");
    }

    switch (*identifier) {
        case AccessorId::Int: {
            const auto integer = std::dynamic_pointer_cast<const IntegerType>(type);
            if (integer != nullptr) {
                return std::make_unique<Int>(integer);
            }
            break;
        }
        case AccessorId::UInt: {
            const auto integer = std::dynamic_pointer_cast<const IntegerType>(type);
            if (integer != nullptr) {
                return std::make_unique<UInt>(integer);
            }
            break;
        }
        case AccessorId::Float: {
            const auto floating = std::dynamic_pointer_cast<const FloatType>(type);
            if (floating != nullptr) {
                return std::make_unique<Float>(floating);
            }
            break;
        }
        case AccessorId::ByteString: {
            const auto string = std::dynamic_pointer_cast<const StringType>(type);
            if (string != nullptr) {
                return std::make_unique<ByteString>(string);
            }
            break;
        }
        case AccessorId::Utf8String: {
            const auto string = std::dynamic_pointer_cast<const StringType>(type);
            if (string != nullptr) {
                return std::make_unique<Utf8String>(string);
            }
            break;
        }
        default:
            break;
    }

    std::string message = "Value does not support the ";
    message += accessor_id_name(*identifier);
    message += " accessor.";
    throw std::invalid_argument(message);
}

[[nodiscard]] auto accessor_identifier(const Accessor& accessor) -> AccessorId {
    const auto identifier = accessor.data_type()->accessor_id();
    if (!identifier.has_value()) {
        throw std::invalid_argument("Value type must have an accessor identifier.");
    }
    return *identifier;
}

}  // namespace

Value::Value(std::shared_ptr<const DataType> type) : accessor_(make_accessor(std::move(type))) {}

Value::Value(std::string_view value) : Value(byte_string()) {
    as<ByteString>().set(value);
}

Value::Value(std::u8string_view value) : Value(utf8_string()) {
    as<Utf8String>().set(value);
}

Value::Value(const Value& other) {
    const auto identifier = accessor_identifier(*other.accessor_);
    switch (identifier) {
        case AccessorId::Int:
            accessor_ = std::make_unique<Int>(static_cast<const Int&>(*other.accessor_));
            return;
        case AccessorId::UInt:
            accessor_ = std::make_unique<UInt>(static_cast<const UInt&>(*other.accessor_));
            return;
        case AccessorId::Float:
            accessor_ = std::make_unique<Float>(static_cast<const Float&>(*other.accessor_));
            return;
        case AccessorId::ByteString:
            accessor_ =
                std::make_unique<ByteString>(static_cast<const ByteString&>(*other.accessor_));
            return;
        case AccessorId::Utf8String:
            accessor_ =
                std::make_unique<Utf8String>(static_cast<const Utf8String&>(*other.accessor_));
            return;
        default:
            break;
    }
    std::string message = "Value does not support the ";
    message += accessor_id_name(identifier);
    message += " accessor.";
    throw std::invalid_argument(message);
}

Value::Value(Value&& other) noexcept : accessor_(std::move(other.accessor_)) {}

auto Value::operator=(const Value& other) -> Value& {
    const auto source_identifier = accessor_identifier(*other.accessor_);
    const auto destination_type = accessor_->data_type();
    const auto destination_identifier = accessor_identifier(*accessor_);
    if (source_identifier != destination_identifier) {
        std::ostringstream message;
        message << "Value of data type " << other.accessor_->data_type()->describe()
                << " cannot be assigned to a value of data type "
                << destination_type->describe() << ".";
        throw std::invalid_argument(message.str());
    }

    switch (destination_identifier) {
        case AccessorId::Int:
            static_cast<Int&>(*accessor_) = static_cast<const Int&>(*other.accessor_);
            break;
        case AccessorId::UInt:
            static_cast<UInt&>(*accessor_) = static_cast<const UInt&>(*other.accessor_);
            break;
        case AccessorId::Float:
            static_cast<Float&>(*accessor_) = static_cast<const Float&>(*other.accessor_);
            break;
        case AccessorId::ByteString:
            static_cast<ByteString&>(*accessor_) =
                static_cast<const ByteString&>(*other.accessor_);
            break;
        case AccessorId::Utf8String:
            static_cast<Utf8String&>(*accessor_) =
                static_cast<const Utf8String&>(*other.accessor_);
            break;
        default: {
            std::string message = "Value does not support the ";
            message += accessor_id_name(destination_identifier);
            message += " accessor.";
            throw std::invalid_argument(message);
        }
    }
    return *this;
}

auto Value::data_type() const -> std::shared_ptr<const DataType> {
    return accessor_->data_type();
}

}  // namespace data
