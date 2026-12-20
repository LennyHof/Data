module;

#include <memory>

export module data.accessor;

import data.data_type;

namespace data {

/**
 * @brief Common contract for values associated with data types.
 */
export class Accessor {
public:
    virtual ~Accessor() = default;

    /// Return the immutable type associated with the value.
    [[nodiscard]] virtual auto data_type() const
        -> std::shared_ptr<const DataType> = 0;

    /// Permanently prevent updates to this value.
    void set_read_only();

    /// Return whether updates to this value are prohibited.
    [[nodiscard]] auto is_read_only() const -> bool;

protected:
    Accessor();
    explicit Accessor(bool read_only);

    /// Reject an update when read-only mode is active.
    void ensure_mutable() const;

private:
    bool read_only_;
};

}  // namespace data
