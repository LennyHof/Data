module;

#include <cstdint>

export module data.uint_adaptor;

import data.integer_type;

namespace data {

/// Provider contract for unsigned integer values.
export class UIntAdaptor {
public:
    virtual ~UIntAdaptor() = default;

    /// Store an unsigned value through the provider.
    virtual void set(const IntegerType& type, std::uint64_t value) = 0;

    /// Read an unsigned value through the provider.
    [[nodiscard]] virtual auto get(const IntegerType& type) const -> std::uint64_t = 0;
};

}  // namespace data
