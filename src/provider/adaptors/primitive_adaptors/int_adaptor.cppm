module;

#include <cstdint>

export module data.int_adaptor;

import data.integer_type;

namespace data {

/// Provider contract for signed integer values.
export class IntAdaptor {
public:
    virtual ~IntAdaptor() = default;

    /// Store a signed value through the provider.
    virtual void set(const IntegerType& type, std::int64_t value) = 0;

    /// Read a signed value through the provider.
    [[nodiscard]] virtual auto get(const IntegerType& type) const -> std::int64_t = 0;
};

}  // namespace data
