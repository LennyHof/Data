module;

#include <cstdint>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

module data.uint_accessor;

import data.type_level;

namespace data {
namespace {

[[nodiscard]] auto maximum(IntegerStorage storage) -> std::uint64_t {
    switch (storage) {
        case IntegerStorage::B8: return 255;
        case IntegerStorage::B16: return 65535;
        case IntegerStorage::B32: return 4294967295ULL;
        case IntegerStorage::B64: return std::numeric_limits<std::uint64_t>::max();
    }
    throw std::invalid_argument("Unknown integer storage.");
}

}  // namespace

UInt::UInt(std::uint64_t value) : type_(uint64()), storage_(value) {}

UInt::UInt(std::shared_ptr<const IntegerType> type)
    : type_(std::move(type)), storage_(std::uint64_t{0}) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Integer type must be access level.");
    }
    if (type_->encoding().value() != IntegerEncoding::Unsigned) {
        throw std::invalid_argument("Integer type must be unsigned.");
    }
}

UInt::UInt(std::unique_ptr<UIntAdaptor> adaptor, std::shared_ptr<const IntegerType> type)
    : type_(std::move(type)), storage_(std::move(adaptor)) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Integer type must be access level.");
    }
    if (type_->encoding().value() != IntegerEncoding::Unsigned) {
        throw std::invalid_argument("Integer type must be unsigned.");
    }
    if (std::get<std::unique_ptr<UIntAdaptor>>(storage_) == nullptr) {
        throw std::invalid_argument("Adaptor must not be null.");
    }
}

UInt::UInt(const UInt& other) : Accessor(), type_(other.type_), storage_(other.get()) {}

UInt::UInt(UInt&& other) noexcept
    : Accessor(other.is_read_only()), type_(std::move(other.type_)),
      storage_(std::move(other.storage_)) {}

auto UInt::operator=(const UInt& other) -> UInt& {
    ensure_mutable();
    set(other.get());
    return *this;
}

auto UInt::data_type() const -> std::shared_ptr<const DataType> {
    return type_;
}

auto UInt::integer_type() const -> std::shared_ptr<const IntegerType> {
    return type_;
}

void UInt::set(std::uint64_t value) {
    ensure_mutable();
    validate(value);
    std::visit([this, value](auto& value_storage) {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, std::uint64_t>) {
            value_storage = value;
        } else {
            value_storage->set(*type_, value);
        }
    }, storage_);
}

auto UInt::get() const -> std::uint64_t {
    return std::visit([this](const auto& value_storage) -> std::uint64_t {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, std::uint64_t>) {
            return value_storage;
        } else {
            return value_storage->get(*type_);
        }
    }, storage_);
}

auto UInt::operator==(const UInt& other) const -> bool {
    return get() == other.get();
}

auto UInt::operator<=>(const UInt& other) const -> std::strong_ordering {
    return get() <=> other.get();
}

void UInt::validate(std::uint64_t value) const {
    const auto upper = maximum(*type_->storage());
    if (value > upper) {
        std::ostringstream message;
        message << "Value " << value << " is out of " << storage_name(*type_->storage())
                << " storage range of 0 to " << upper << ".";
        throw std::invalid_argument(message.str());
    }
}

}  // namespace data
