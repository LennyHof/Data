module;

#include <memory>
#include <string>
#include <string_view>

export module data.default_utf8_string_adaptor;

import data.string_type;
import data.utf8_string_adaptor;

namespace data {

/**
 * @brief Temporary UTF-8 storage owned by one accessor.
 */
export class DefaultUtf8StringAdaptor final : public Utf8StringAdaptor {
public:
    explicit DefaultUtf8StringAdaptor(std::shared_ptr<const StringType> type);

    void set(const StringType& type, std::u8string_view value) override;
    [[nodiscard]] auto get(const StringType& type) const
        -> std::u8string_view override;

private:
    std::shared_ptr<const StringType> type_;
    std::u8string value_;
};

}  // namespace data
