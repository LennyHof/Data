module;

export module data.float_adaptor;

import data.float_type;

namespace data {

/// Provider contract for floating-point values.
export class FloatAdaptor {
public:
    virtual ~FloatAdaptor() = default;

    /// Store a floating-point value through the provider.
    virtual void set(const FloatType& type, double value) = 0;

    /// Read a floating-point value through the provider.
    [[nodiscard]] virtual auto get(const FloatType& type) const -> double = 0;
};

}  // namespace data
