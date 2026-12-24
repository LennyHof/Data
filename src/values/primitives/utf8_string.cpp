module;

#include <compare>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <utility>

module data.utf8_string_accessor;

import data.default_provider;
import data.storage;
import data.type_level;

namespace data {

Utf8String::Utf8String(std::shared_ptr<const StringType> type)
    : type_(std::move(type)) {
    validate_type();
    adaptor_ = default_provider().make_utf8_string(type_);
}

Utf8String::Utf8String(std::unique_ptr<Utf8StringAdaptor> adaptor,
                       std::shared_ptr<const StringType> type)
    : type_(std::move(type)), adaptor_(std::move(adaptor)) {
    validate_type();
    if (adaptor_ == nullptr) {
        throw std::invalid_argument("Adaptor must not be null.");
    }
}

Utf8String::Utf8String(const Utf8String& other)
    : Accessor(), type_(other.type_),
      adaptor_(default_provider().make_utf8_string(other.type_)) {
    adaptor_->set(*type_, other.get());
}

Utf8String::Utf8String(Utf8String&& other) noexcept
    : Accessor(other.is_read_only()), type_(std::move(other.type_)),
      adaptor_(std::move(other.adaptor_)) {}

auto Utf8String::operator=(const Utf8String& other) -> Utf8String& {
    if (this == &other) {
        return *this;
    }
    ensure_mutable();
    const auto value = other.get();
    set(value);
    return *this;
}

auto Utf8String::data_type() const -> std::shared_ptr<const DataType> {
    return type_;
}

auto Utf8String::string_type() const -> std::shared_ptr<const StringType> {
    return type_;
}

void Utf8String::set(std::u8string_view value) {
    ensure_mutable();
    validate_length(value.size());
    adaptor_->set(*type_, value);
}

auto Utf8String::get() const -> std::u8string_view {
    return adaptor_->get(*type_);
}

auto Utf8String::operator==(const Utf8String& other) const -> bool {
    return get() == other.get();
}

auto Utf8String::operator<=>(const Utf8String& other) const
    -> std::strong_ordering {
    return get() <=> other.get();
}

void Utf8String::validate_type() const {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("String type must be access level.");
    }
    if (!type_->encoding().has_value() ||
        *type_->encoding() != StringEncoding::Utf8) {
        throw std::invalid_argument("String type encoding must be Utf8.");
    }
}

void Utf8String::validate_length(std::size_t length) const {
    const auto& storage = *type_->storage();
    if (storage.mode() == Storage::Mode::FixedCapacity &&
        length > *storage.value()) {
        throw std::invalid_argument(
            "UTF-8 string value exceeds configured fixed storage limit.");
    }
}

}  // namespace data
