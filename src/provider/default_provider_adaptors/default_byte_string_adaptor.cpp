module;

#include <memory>
#include <stdexcept>
#include <string_view>
#include <utility>

module data.default_byte_string_adaptor;

import data.storage;
import data.type_level;

namespace data {

DefaultByteStringAdaptor::DefaultByteStringAdaptor(
    std::shared_ptr<const StringType> type)
    : type_(std::move(type)) {
    if (type_ == nullptr || type_->level() != TypeLevel::Access) {
        throw std::invalid_argument("String type must be access level.");
    }
    if (!type_->encoding().has_value() ||
        *type_->encoding() != StringEncoding::Byte) {
        throw std::invalid_argument("String type encoding must be Byte.");
    }

    const auto& storage = *type_->storage();
    switch (storage.mode()) {
        case Storage::Mode::FixedSize:
            value_.resize(*storage.value());
            break;
        case Storage::Mode::FixedCapacity:
        case Storage::Mode::InitialCapacity:
            value_.reserve(*storage.value());
            break;
        case Storage::Mode::VariableSize:
            break;
    }
}

void DefaultByteStringAdaptor::set(const StringType&, std::string_view value) {
    value_.assign(value);
}

auto DefaultByteStringAdaptor::get(const StringType&) const -> std::string_view {
    return value_;
}

}  // namespace data
