module;

#include <memory>
#include <optional>
#include <string>

export module data.set_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.composite_type;
import data.ordering;
import data.type;

namespace data {

/**
 * @brief Set data type: a grouping of unique values, with optional element
 *        type and ordering.
 */
export class SetType final : public CompositeType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Set;

    /**
     * @brief Create a set data type.
     * @param element_type Optional element type.
     * @param ordering Optional Ordered or Unordered element ordering.
     * @throws std::invalid_argument For an ordered set with a specified
     *         non-comparable element type.
     */
    explicit SetType(std::shared_ptr<const Type> element_type = nullptr,
                     std::optional<Ordering> ordering = {});

    /// Return the optional element type.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    /// Return the optional ordering.
    [[nodiscard]] auto ordering() const -> std::optional<Ordering> { return ordering_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::shared_ptr<const Type> element_;
    std::optional<Ordering> ordering_;
};

/**
 * @brief Create a Set type.
 * @param element_type Optional element type.
 * @param ordering Optional Ordered or Unordered element ordering.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For an ordered set with a specified
 *         non-comparable element type.
 */
export [[nodiscard]] auto make_set(std::shared_ptr<const Type> element_type = nullptr,
                                   std::optional<Ordering> ordering = {})
    -> std::shared_ptr<const SetType>;

/// Predefined unconstrained Set.
export [[nodiscard]] auto set() -> std::shared_ptr<const SetType>;

/// Predefined Ordered Set with no element type.
export [[nodiscard]] auto ordered_set() -> std::shared_ptr<const SetType>;

/// Predefined Unordered Set with no element type.
export [[nodiscard]] auto unordered_set() -> std::shared_ptr<const SetType>;

}  // namespace data
