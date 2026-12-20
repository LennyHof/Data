module;

#include <stdexcept>

module data.accessor;

namespace data {

Accessor::Accessor() : read_only_(false) {}

Accessor::Accessor(bool read_only) : read_only_(read_only) {}

void Accessor::set_read_only() {
    read_only_ = true;
}

auto Accessor::is_read_only() const -> bool {
    return read_only_;
}

void Accessor::ensure_mutable() const {
    if (read_only_) {
        throw std::invalid_argument("Unable to update a read-only value.");
    }
}

}  // namespace data
