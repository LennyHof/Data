module;

#include <cmath>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

module data.float_accessor;

import data.type_level;

namespace data {
namespace {

[[nodiscard]] auto finite_limit(FloatStorage storage) -> double {
    switch (storage) {
        case FloatStorage::B32:
            return static_cast<double>(std::numeric_limits<float>::max());
        case FloatStorage::B64:
            return std::numeric_limits<double>::max();
    }
    throw std::invalid_argument("Unknown float storage.");
}

}  // namespace

Float::Float(double value) : type_(float64()), storage_(value) {
    validate(value);
}

Float::Float(std::shared_ptr<const FloatType> type)
    : type_(std::move(type)), storage_(double{0.0}) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Float type must be access level.");
    }
}

Float::Float(std::unique_ptr<FloatAdaptor> adaptor, std::shared_ptr<const FloatType> type)
    : type_(std::move(type)), storage_(std::move(adaptor)) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("Float type must be access level.");
    }
    if (std::get<std::unique_ptr<FloatAdaptor>>(storage_) == nullptr) {
        throw std::invalid_argument("Adaptor must not be null.");
    }
}

Float::Float(const Float& other) : Accessor(), type_(other.type_), storage_(other.get()) {}

Float::Float(Float&& other) noexcept
    : Accessor(other.is_read_only()), type_(std::move(other.type_)),
      storage_(std::move(other.storage_)) {}

auto Float::operator=(const Float& other) -> Float& {
    ensure_mutable();
    set(other.get());
    return *this;
}

auto Float::data_type() const -> std::shared_ptr<const DataType> {
    return type_;
}

auto Float::float_type() const -> std::shared_ptr<const FloatType> {
    return type_;
}

void Float::set(double value) {
    ensure_mutable();
    validate(value);
    std::visit([this, value](auto& value_storage) {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, double>) {
            value_storage = value;
        } else {
            value_storage->set(*type_, value);
        }
    }, storage_);
}

auto Float::get() const -> double {
    return std::visit([this](const auto& value_storage) -> double {
        using Stored = std::decay_t<decltype(value_storage)>;
        if constexpr (std::is_same_v<Stored, double>) {
            return value_storage;
        } else {
            return value_storage->get(*type_);
        }
    }, storage_);
}

auto Float::operator==(const Float& other) const -> bool {
    return get() == other.get();
}

auto Float::operator<=>(const Float& other) const -> std::partial_ordering {
    return get() <=> other.get();
}

void Float::validate(double value) const {
    const auto limit = finite_limit(*type_->storage());
    if (!std::isfinite(value) || value < -limit || value > limit) {
        std::ostringstream message;
        message << std::setprecision(std::numeric_limits<double>::max_digits10)
                << "Value " << value << " is out of " << storage_name(*type_->storage())
                << " storage range of " << -limit << " to " << limit << ".";
        throw std::invalid_argument(message.str());
    }
}

}  // namespace data
