module;

#include <memory>
#include <stdexcept>
#include <string_view>
#include <utility>

module data.default_utf8_string_adaptor;

import data.storage;
import data.type_level;

namespace data {

DefaultUtf8StringAdaptor::DefaultUtf8StringAdaptor(
    std::shared_ptr<const StringType> type)
    : type_(std::move(type)) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("String type must be access level.");
    }
    if (!type_->encoding().has_value() ||
        *type_->encoding() != StringEncoding::Utf8) {
        throw std::invalid_argument("String type encoding must be Utf8.");
    }

    const auto& storage = *type_->storage();
    switch (storage.mode()) {
        case Storage::Mode::FixedSize:
            throw std::invalid_argument("UTF-8 string cannot use Fixed Size storage.");
        case Storage::Mode::FixedCapacity:
        case Storage::Mode::InitialCapacity:
            value_.reserve(*storage.value());
            break;
        case Storage::Mode::VariableSize:
            break;
    }
}

void DefaultUtf8StringAdaptor::set(const StringType&, std::u8string_view value) {
    value_.assign(value);
}

auto DefaultUtf8StringAdaptor::get(const StringType&) const -> std::u8string_view {
    return value_;
}

}  // namespace data
