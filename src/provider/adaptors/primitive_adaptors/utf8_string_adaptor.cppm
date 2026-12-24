module;

#include <string_view>

export module data.utf8_string_adaptor;

import data.string_type;

namespace data {

/**
 * @brief Provider contract for UTF-8-string values.
 */
export class Utf8StringAdaptor {
public:
    virtual ~Utf8StringAdaptor() = default;

    /**
     * @brief Replace the value associated with an exact type.
     * @param type The exact string type retained by the accessor.
     * @param value Exact UTF-8 code units to store without transformation.
     * @throws Propagates provider failures unchanged.
     */
    virtual void set(const StringType& type, std::u8string_view value) = 0;

    /**
     * @brief Read the value associated with an exact type.
     * @param type The exact string type retained by the accessor.
     * @return A borrowed view valid as documented by the adaptor
     *         implementation, normally until mutation or destruction.
     * @throws Propagates provider failures unchanged.
     */
    [[nodiscard]] virtual auto get(const StringType& type) const
        -> std::u8string_view = 0;
};

}  // namespace data
