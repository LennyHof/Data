module;

#include <concepts>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

export module data.type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;

namespace data {

/**
 * @brief Immutable root type value (FR-001, FR-004).
 *
 * A Type contains exactly one data type or one data type category, never
 * both. Identity, properties, and level never change after construction.
 */
export class Type {
public:
    /**
     * @brief Create a type that contains exactly one data type.
     * @throws std::invalid_argument When the data type is null.
     */
    explicit Type(std::shared_ptr<const DataType> data_type) : content_(std::move(data_type)) {
        const auto& content = std::get<std::shared_ptr<const DataType>>(content_);
        if (content == nullptr) {
            throw std::invalid_argument(
                "A type must contain a data type or a data type category");
        }
        id_ = content->id();
    }

    /**
     * @brief Create a type that contains exactly one data type category.
     * @throws std::invalid_argument When the category is null.
     */
    explicit Type(std::shared_ptr<const DataTypeCategory> category)
        : content_(std::move(category)) {
        const auto& content = std::get<std::shared_ptr<const DataTypeCategory>>(content_);
        if (content == nullptr) {
            throw std::invalid_argument(
                "A type must contain a data type or a data type category");
        }
        id_ = content->id();
    }

    /// Return the stable identifier of the contained data type or category.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Return the stable short name for this type (FR-003).
    [[nodiscard]] auto short_name() const -> std::string_view { return data::short_name(id_); }

    /// True when this type contains a data type category.
    [[nodiscard]] auto is_category() const -> bool { return content_.index() == 1; }

    /// Return the contained data type, or null when this type holds a category.
    [[nodiscard]] auto data_type() const -> const DataType* {
        const auto* content = std::get_if<std::shared_ptr<const DataType>>(&content_);
        return content != nullptr ? content->get() : nullptr;
    }

    /// Return the contained category, or null when this type holds a data type.
    [[nodiscard]] auto category() const -> const DataTypeCategory* {
        const auto* content = std::get_if<std::shared_ptr<const DataTypeCategory>>(&content_);
        return content != nullptr ? content->get() : nullptr;
    }

    /// Return the level stored during construction (FR-021..023, FR-028).
    [[nodiscard]] auto level() const -> TypeLevel {
        return is_category() ? category()->level() : data_type()->level();
    }

    /**
     * @brief Return the complete description (FR-005).
     *
     * Unspecified optional properties appear as "None". The contained data
     * type or category builds its description once and caches it.
     */
    [[nodiscard]] auto describe() const -> std::string {
        return is_category() ? category()->describe() : data_type()->describe();
    }

    /**
     * @brief Detailed compatibility check of this provided type against a
     *        required type (FR-006, FR-007).
     * @param required The required type.
     * @return A success result with no details, or the first incompatibility
     *         found at its (possibly nested) position.
     */
    [[nodiscard]] auto check_compatibility(const Type& required) const -> CompatibilityResult {
        if (const auto* required_category = required.category()) {
            if (const auto* provided_category = category()) {
                return required_category->check_provided_category(*provided_category);
            }
            return required_category->check_provided_data_type(*data_type());
        }
        if (is_category()) {
            // A provided category never satisfies a concrete required data type (FR-007).
            return incompatible_result(
                describe(), required.describe(),
                "a provided category cannot satisfy a concrete required data type");
        }
        return required.data_type()->check_provided(*data_type());
    }

    /// True when this provided type satisfies the required type (FR-006).
    [[nodiscard]] auto is_compatible_with(const Type& required) const -> bool {
        return check_compatibility(required).compatible;
    }

private:
    std::variant<std::shared_ptr<const DataType>, std::shared_ptr<const DataTypeCategory>>
        content_;
    TypeId id_{};
};

/**
 * @brief A type-like value that exposes a description and a level.
 */
export template <typename T>
concept type_describable = requires(const T& value) {
    { value.describe() } -> std::convertible_to<std::string>;
    { value.level() } -> std::same_as<TypeLevel>;
};

/**
 * @brief A type that exposes an optional nested element type.
 */
export template <typename T>
concept element_bearing = requires(const T& value) {
    { value.element_type() } -> std::convertible_to<std::shared_ptr<const Type>>;
};

/**
 * @brief Check a required element constraint against a provided element-bearing
 *        type (FR-016, FR-019, FR-025, FR-026).
 *
 * A provided type without an element type is incompatible. Element types are
 * compared recursively with the full provided-versus-required rules. On an
 * element failure, the result states the nested element position.
 *
 * @param provided The provided type that may carry an element type.
 * @param provided_description The FR-005 description of the provided type.
 * @param provided_short_name Short name of the provided type.
 * @param required_element The required element type.
 * @param required_description The FR-005 description of the required type.
 * @param required_short_name Short name of the required type.
 */
export template <element_bearing Provided>
[[nodiscard]] auto check_element_constraint(const Provided& provided,
                                            const std::string& provided_description,
                                            std::string_view provided_short_name,
                                            const Type& required_element,
                                            const std::string& required_description,
                                            std::string_view required_short_name)
    -> CompatibilityResult {
    const auto element = provided.element_type();
    if (element == nullptr) {
        return incompatible_result(provided_description, required_description,
                                   "the required element type is not specified in the provided type");
    }
    auto element_result = element->check_compatibility(required_element);
    if (element_result.compatible) {
        return element_result;
    }
    return element_position_result(provided_short_name, required_short_name,
                                   element_result.details);
}

}  // namespace data
