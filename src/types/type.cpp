module;

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

module data.type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.detail;

namespace data {

// A Type satisfies the describable concept it exports.
static_assert(type_describable<Type>);

// A Type holds exactly one data type or one category, never both (FR-001).
Type::Type(std::unique_ptr<const DataType> data_type) : content_(std::move(data_type)) {
    const auto& content = std::get<std::unique_ptr<const DataType>>(content_);
    if (content == nullptr) {
        throw std::invalid_argument("A type must contain a data type or a data type category");
    }
    id_ = content->id();
}

Type::Type(std::unique_ptr<const DataTypeCategory> category) : content_(std::move(category)) {
    const auto& content = std::get<std::unique_ptr<const DataTypeCategory>>(content_);
    if (content == nullptr) {
        throw std::invalid_argument("A type must contain a data type or a data type category");
    }
    id_ = content->id();
}

auto Type::data_type() const -> const DataType* {
    const auto* content = std::get_if<std::unique_ptr<const DataType>>(&content_);
    return content != nullptr ? content->get() : nullptr;
}

auto Type::category() const -> const DataTypeCategory* {
    const auto* content = std::get_if<std::unique_ptr<const DataTypeCategory>>(&content_);
    return content != nullptr ? content->get() : nullptr;
}

// The level was computed and stored during construction (FR-021..023, FR-028).
auto Type::level() const -> TypeLevel {
    return is_category() ? category()->level() : data_type()->level();
}

// The contained data type or category builds and caches its description (FR-005).
auto Type::describe() const -> std::string {
    return is_category() ? category()->describe() : data_type()->describe();
}

// Dispatch the provided-versus-required check to the required side (FR-006, FR-007).
auto Type::check_compatibility(const Type& required) const -> CompatibilityResult {
    if (const auto* required_category = required.category()) {
        if (const auto* provided_category = category()) {
            return required_category->check_provided_category(*provided_category);
        }
        return required_category->check_provided_data_type(*data_type());
    }
    if (is_category()) {
        // A provided category never satisfies a concrete required data type (FR-007).
        return detail::incompatible_result(
            describe(), required.describe(),
            "a provided category cannot satisfy a concrete required data type");
    }
    return required.data_type()->check_provided(*data_type());
}

// is_compatible_with(r) holds exactly when check_compatibility(r).compatible (FR-006).
auto Type::is_compatible_with(const Type& required) const -> bool {
    return check_compatibility(required).compatible;
}

}  // namespace data
