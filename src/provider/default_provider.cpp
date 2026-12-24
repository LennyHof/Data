module;

#include <memory>
#include <utility>

module data.default_provider;

import data.byte_string_adaptor;
import data.default_byte_string_adaptor;
import data.default_utf8_string_adaptor;
import data.string_type;
import data.utf8_string_adaptor;

namespace data {
namespace {

class DefaultProvider final : public Provider {
public:
    auto make_byte_string(std::shared_ptr<const StringType> type) const
        -> std::unique_ptr<ByteStringAdaptor> override {
        return std::make_unique<DefaultByteStringAdaptor>(std::move(type));
    }

    auto make_utf8_string(std::shared_ptr<const StringType> type) const
        -> std::unique_ptr<Utf8StringAdaptor> override {
        return std::make_unique<DefaultUtf8StringAdaptor>(std::move(type));
    }
};

}  // namespace

auto default_provider() -> const Provider& {
    static const DefaultProvider provider;
    return provider;
}

}  // namespace data
