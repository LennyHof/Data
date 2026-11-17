module;

#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <variant>

export module data.type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.detail;

namespace data {

/**
 * @brief A concrete data type class that Type::as can return.
 */
export template <typename T>
concept concrete_data_type = std::derived_from<T, DataType> && requires {
    { T::kTypeId } -> std::convertible_to<TypeId>;
};

/**
 * @brief A concrete category class that Type::as can return.
 */
export template <typename T>
concept concrete_category = std::derived_from<T, DataTypeCategory> && requires {
    { T::kTypeId } -> std::convertible_to<TypeId>;
};

/**
 * @brief A concrete data type or category class that Type::as can return.
 */
export template <typename T>
concept concrete_content = concrete_data_type<T> || concrete_category<T>;

/**
 * @brief Immutable root type value.
 *
 * A Type contains exactly one data type or one data type category, never
 * both, and owns it uniquely. Identity, properties, and level never change
 * after construction. Type objects are never copied; they circulate as
 * shared pointers returned by factory functions.
 */
export class Type {
public:
    Type(const Type&) = delete;             // types are never copied;
    auto operator=(const Type&) -> Type& = delete;  // they circulate as shared pointers

    /**
     * @brief Create a type that contains exactly one data type.
     * @param data_type The data type; must not be null.
     * @throws std::invalid_argument When the data type is null.
     */
    explicit Type(std::unique_ptr<const DataType> data_type);

    /**
     * @brief Create a type that contains exactly one data type category.
     * @param category The category; must not be null.
     * @throws std::invalid_argument When the category is null.
     */
    explicit Type(std::unique_ptr<const DataTypeCategory> category);

    /// Return the stable identifier of the contained data type or category.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Return the level computed and stored during construction.
    [[nodiscard]] auto level() const -> TypeLevel;

    /**
     * @brief Return the complete description.
     *
     * Unspecified optional properties appear as "None". The contained data
     * type or category builds its description once and caches it.
     */
    [[nodiscard]] auto describe() const -> std::string;

    /**
     * @brief Detailed compatibility check of this provided type against a
     *        required type.
     * @param required The required type.
     * @return A success result with no details, or the first incompatibility
     *         found at its (possibly nested) position.
     */
    [[nodiscard]] auto check_compatibility(const Type& required) const -> CompatibilityResult;

    /// True when this provided type satisfies the required type.
    [[nodiscard]] auto is_compatible_with(const Type& required) const -> bool;

    /// True when values of the contained data type or category support
    /// comparison.
    [[nodiscard]] auto values_comparable() const -> bool;

    /**
     * @brief Return the contained concrete data type or category.
     * @tparam T The requested concrete data type or category class.
     * @return A reference to the contained content.
     * @throws std::invalid_argument When the contained content is not a T;
     *         the message names the actual and the requested types.
     */
    template <concrete_content T>
    [[nodiscard]] auto as() const -> const T& {
        if (T::kTypeId != id_) {
            throw_content_mismatch(T::kTypeId);
        }
        // The identifier match proves the dynamic type, so the downcast is safe.
        if constexpr (concrete_data_type<T>) {
            return *static_cast<const T*>(data_type());
        } else {
            return *static_cast<const T*>(category());
        }
    }

private:
    [[noreturn]] void throw_content_mismatch(TypeId requested) const;

    [[nodiscard]] auto is_category() const -> bool { return content_.index() == 1; }
    [[nodiscard]] auto data_type() const -> const DataType*;
    [[nodiscard]] auto category() const -> const DataTypeCategory*;

    std::variant<std::unique_ptr<const DataType>, std::unique_ptr<const DataTypeCategory>>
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
 * @brief Render the element type of an element-bearing type for a description.
 * @param value The type that may carry an element type.
 * @return The element type's full description, or "None" when unspecified.
 */
export template <element_bearing T>
[[nodiscard]] auto element_description(const T& value) -> std::string {
    const auto element = value.element_type();
    return element != nullptr ? element->describe() : std::string{"None"};
}

/**
 * @brief Check a required element constraint against a provided element-bearing type.
 *
 * A provided type without an element type is incompatible. Element types are
 * compared recursively with the full provided-versus-required rules. On an
 * element failure, the result states the nested element position.
 *
 * @param provided The provided type that may carry an element type.
 * @param provided_description The description of the provided type.
 * @param provided_name Type ID name of the provided type.
 * @param required_element The required element type.
 * @param required_description The description of the required type.
 * @param required_name Type ID name of the required type.
 */
export template <element_bearing Provided>
[[nodiscard]] auto check_element_constraint(const Provided& provided,
                                            const std::string& provided_description,
                                            std::string_view provided_name,
                                            const Type& required_element,
                                            const std::string& required_description,
                                            std::string_view required_name)
    -> CompatibilityResult {
    const auto element = provided.element_type();
    if (element == nullptr) {
        return detail::incompatible_result(
            provided_description, required_description,
            "the required element type is not specified in the provided type");
    }
    auto element_result = element->check_compatibility(required_element);
    if (element_result.compatible) {
        return element_result;
    }
    return detail::element_position_result(provided_name, required_name, element_result.details);
}

}  // namespace data
