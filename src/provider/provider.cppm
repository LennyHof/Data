module;

#include <memory>

export module data.provider;

import data.byte_string_adaptor;
import data.string_type;
import data.utf8_string_adaptor;

namespace data {

/**
 * @brief Factory for concrete provider adaptors.
 *
 * A successful factory call transfers exclusive adaptor ownership to the
 * caller. Factory failures propagate unchanged.
 */
export class Provider {
public:
    virtual ~Provider() = default;

    /**
     * @brief Create a byte-string adaptor.
     * @param type The exact type to retain and pass to adaptor operations.
     * @return Exclusive ownership of a new adaptor.
     * @throws Propagates provider failures unchanged.
     */
    [[nodiscard]] virtual auto make_byte_string(
        std::shared_ptr<const StringType> type) const
        -> std::unique_ptr<ByteStringAdaptor> = 0;

    /**
     * @brief Create a UTF-8-string adaptor.
     * @param type The exact type to retain and pass to adaptor operations.
     * @return Exclusive ownership of a new adaptor.
     * @throws Propagates provider failures unchanged.
     */
    [[nodiscard]] virtual auto make_utf8_string(
        std::shared_ptr<const StringType> type) const
        -> std::unique_ptr<Utf8StringAdaptor> = 0;
};

}  // namespace data
