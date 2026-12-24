module;

#include <compare>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <utility>

module data.byte_string_accessor;

import data.default_provider;
import data.storage;
import data.type_level;

namespace data {

ByteString::ByteString(std::shared_ptr<const StringType> type)
    : type_(std::move(type)) {
    validate_type();
    adaptor_ = default_provider().make_byte_string(type_);
}

ByteString::ByteString(std::unique_ptr<ByteStringAdaptor> adaptor,
                       std::shared_ptr<const StringType> type)
    : type_(std::move(type)), adaptor_(std::move(adaptor)) {
    validate_type();
    if (adaptor_ == nullptr) {
        throw std::invalid_argument("Adaptor must not be null.");
    }
}

ByteString::ByteString(const ByteString& other)
    : Accessor(), type_(other.type_),
      adaptor_(default_provider().make_byte_string(other.type_)) {
    adaptor_->set(*type_, other.get());
}

ByteString::ByteString(ByteString&& other) noexcept
    : Accessor(other.is_read_only()), type_(std::move(other.type_)),
      adaptor_(std::move(other.adaptor_)) {}

auto ByteString::operator=(const ByteString& other) -> ByteString& {
    if (this == &other) {
        return *this;
    }
    ensure_mutable();
    const auto value = other.get();
    set(value);
    return *this;
}

auto ByteString::data_type() const -> std::shared_ptr<const DataType> {
    return type_;
}

auto ByteString::string_type() const -> std::shared_ptr<const StringType> {
    return type_;
}

void ByteString::set(std::string_view value) {
    ensure_mutable();
    validate_length(value.size());
    adaptor_->set(*type_, value);
}

auto ByteString::get() const -> std::string_view {
    return adaptor_->get(*type_);
}

auto ByteString::operator==(const ByteString& other) const -> bool {
    return get() == other.get();
}

auto ByteString::operator<=>(const ByteString& other) const
    -> std::strong_ordering {
    return get() <=> other.get();
}

void ByteString::validate_type() const {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("String type must be access level.");
    }
    if (!type_->encoding().has_value() ||
        *type_->encoding() != StringEncoding::Byte) {
        throw std::invalid_argument("String type encoding must be Byte.");
    }
}

void ByteString::validate_length(std::size_t length) const {
    const auto& storage = *type_->storage();
    if ((storage.mode() == Storage::Mode::FixedSize ||
         storage.mode() == Storage::Mode::FixedCapacity) &&
        length > *storage.value()) {
        throw std::invalid_argument(
            "Byte string value exceeds configured fixed storage limit.");
    }
}

}  // namespace data
