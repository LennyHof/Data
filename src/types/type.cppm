module;

#include <concepts>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

export module data.type;

import data.accessor_id;
import data.type_id;
import data.type_level;
import data.compatibility;
import data.detail;

namespace data {

/**
 * @brief Immutable polymorphic root for data types and data type categories.
 */
export class Type : public std::enable_shared_from_this<Type> {
public:
    virtual ~Type() = default;
    Type(const Type&) = delete;
    auto operator=(const Type&) -> Type& = delete;

    [[nodiscard]] auto id() const -> TypeId { return id_; }
    [[nodiscard]] auto level() const -> TypeLevel { return level_; }
    [[nodiscard]] auto accessor_id() const -> std::optional<AccessorId> { return accessor_id_; }

    /**
     * @brief Return the complete description.
     *
     * The complete object builds its description once and caches it.
     */
    [[nodiscard]] auto describe() const -> const std::string&;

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

    /// True when values of this type support comparison.
    [[nodiscard]] auto values_comparable() const -> bool;

    /**
     * @brief Return a shared handle to this object as a descendant type.
     * @tparam T A concrete or intermediate descendant of Type.
     * @throws std::invalid_argument When this object is not the requested type.
     */
    template <typename T>
        requires std::derived_from<T, Type>
    [[nodiscard]] auto as() const -> std::shared_ptr<const T> {
        const auto* target = dynamic_cast<const T*>(this);
        if (target == nullptr) {
            if constexpr (requires { T::kTypeId; }) {
                throw_type_mismatch(type_id_name(T::kTypeId));
            } else {
                throw_type_mismatch(T::kTypeName);
            }
        }
        return std::shared_ptr<const T>(shared_from_this(), target);
    }

protected:
    Type(TypeId id, TypeLevel level, bool values_comparable,
         std::optional<AccessorId> accessor_id);

    [[nodiscard]] virtual auto build_description() const -> std::string = 0;
    [[nodiscard]] virtual auto check_provided_type(const Type& provided) const
        -> CompatibilityResult = 0;

private:
    [[noreturn]] void throw_type_mismatch(std::string_view requested) const;

    TypeId id_;
    TypeLevel level_;
    bool values_comparable_;
    std::optional<AccessorId> accessor_id_;
    detail::DescriptionCache cache_;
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
