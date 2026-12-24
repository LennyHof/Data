module;

#include <memory>
#include <string>
#include <string_view>

export module data.default_byte_string_adaptor;

import data.byte_string_adaptor;
import data.string_type;

namespace data {

/**
 * @brief Temporary byte storage owned by one accessor.
 */
export class DefaultByteStringAdaptor final : public ByteStringAdaptor {
public:
    explicit DefaultByteStringAdaptor(std::shared_ptr<const StringType> type);

    void set(const StringType& type, std::string_view value) override;
    [[nodiscard]] auto get(const StringType& type) const -> std::string_view override;

private:
    std::shared_ptr<const StringType> type_;
    std::string value_;
};

}  // namespace data
