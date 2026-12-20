module;

#include <cstdint>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

module data.int_accessor;

import data.type_level;

namespace data {
namespace {

[[nodiscard]] auto limits(IntegerStorage storage) -> std::pair<std::int64_t, std::int64_t> {
    switch (storage) {
        case IntegerStorage::B8: return {-128, 127};
        case IntegerStorage::B16: return {-32768, 32767};
        case IntegerStorage::B32:
            return {-std::int64_t{2147483648}, std::int64_t{2147483647}};
        case IntegerStorage::B64:
            return {std::numeric_limits<std::int64_t>::min(),
                    std::numeric_limits<std::int64_t>::max()};
    }
    throw std::invalid_argument("Unknown integer storage.");
}

[[nodiscard]] auto range_message(IntegerStorage storage, std::int64_t value,
                                 std::int64_t minimum, std::int64_t maximum) -> std::string {
    std::ostringstream message;
    message << "Value " << value << " is out of " << storage_name(storage)
            << " storage range of " << minimum << " to " << maximum << ".";
    return message.str();
}

}  // namespace

Int::Int(std::int64_t value) : type_(int64()), storage_(value) {}

Int::Int(std::shared_ptr<const IntegerType> type)
    : type_(std::move(type)), storage_(std::int64_t{0}) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Integer type must be access level.");
    }
    if (type_->encoding().value() != IntegerEncoding::Signed) {
        throw std::invalid_argument("Integer type must be signed.");
    }
}

Int::Int(std::unique_ptr<IntAdaptor> adaptor, std::shared_ptr<const IntegerType> type)
    : type_(std::move(type)), storage_(std::move(adaptor)) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Integer type must be access level.");
    }
    if (type_->encoding().value() != IntegerEncoding::Signed) {
        throw std::invalid_argument("Integer type must be signed.");
    }
    if (std::get<std::unique_ptr<IntAdaptor>>(storage_) == nullptr) {
        throw std::invalid_argument("Adaptor must not be null.");
    }
}

Int::Int(const Int& other) : Accessor(), type_(other.type_), storage_(other.get()) {}

Int::Int(Int&& other) noexcept
    : Accessor(other.is_read_only()), type_(std::move(other.type_)),
      storage_(std::move(other.storage_)) {}

auto Int::operator=(const Int& other) -> Int& {
    ensure_mutable();
    set(other.get());
    return *this;
}

auto Int::data_type() const -> std::shared_ptr<const DataType> {
    return type_;
}

auto Int::integer_type() const -> std::shared_ptr<const IntegerType> {
    return type_;
}

void Int::set(std::int64_t value) {
    ensure_mutable();
    validate(value);
    std::visit([this, value](auto& value_storage) {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, std::int64_t>) {
            value_storage = value;
        } else {
            value_storage->set(*type_, value);
        }
    }, storage_);
}

auto Int::get() const -> std::int64_t {
    return std::visit([this](const auto& value_storage) -> std::int64_t {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, std::int64_t>) {
            return value_storage;
        } else {
            return value_storage->get(*type_);
        }
    }, storage_);
}

auto Int::operator==(const Int& other) const -> bool {
    return get() == other.get();
}

auto Int::operator<=>(const Int& other) const -> std::strong_ordering {
    return get() <=> other.get();
}

void Int::validate(std::int64_t value) const {
    const auto [minimum, maximum] = limits(*type_->storage());
    if (value < minimum || value > maximum) {
        throw std::invalid_argument(range_message(*type_->storage(), value, minimum, maximum));
    }
}

}  // namespace data
