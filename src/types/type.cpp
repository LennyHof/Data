module;

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

module data.type;

import data.type_id;
import data.type_level;
import data.accessor_id;
import data.compatibility;
import data.detail;

namespace data {

static_assert(type_describable<Type>);

Type::Type(TypeId id, TypeLevel level, bool values_comparable,
           std::optional<AccessorId> accessor_id)
    : id_(id),
      level_(level),
      values_comparable_(values_comparable),
      accessor_id_(accessor_id) {}

auto Type::describe() const -> const std::string& {
    return cache_.get([this] { return build_description(); });
}

auto Type::check_compatibility(const Type& required) const -> CompatibilityResult {
    return required.check_provided_type(*this);
}

auto Type::is_compatible_with(const Type& required) const -> bool {
    return check_compatibility(required).compatible;
}

auto Type::values_comparable() const -> bool {
    return values_comparable_;
}

void Type::throw_type_mismatch(std::string_view requested) const {
    std::string message = "Type object's type is ";
    message += type_id_name(id_);
    message += ", not ";
    message += requested;
    message += ".";
    throw std::invalid_argument(message);
}

}  // namespace data
