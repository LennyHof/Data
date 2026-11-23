module;

#include <memory>
#include <optional>
#include <string>

export module data.map_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.composite_type;
import data.ordering;
import data.type;

namespace data {

/**
 * @brief Map data type: a grouping of key-value pairs with unique keys, with
 *        optional key type, value type, and key ordering.
 */
export class MapType final : public CompositeType {
public:
    /// Stable identifier of this concrete type; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Map;

    /**
     * @brief Create a map data type.
     * @param key_type Optional key type.
     * @param value_type Optional value type.
     * @param ordering Optional Ordered or Unordered key ordering.
     * @throws std::invalid_argument For an ordered map with a specified
     *         non-comparable key type.
     */
    explicit MapType(std::shared_ptr<const Type> key_type = nullptr,
                     std::shared_ptr<const Type> value_type = nullptr,
                     std::optional<Ordering> ordering = {});

    /// Return the optional key type.
    [[nodiscard]] auto key_type() const -> std::shared_ptr<const Type> { return key_; }

    /// Return the optional value type.
    [[nodiscard]] auto value_type() const -> std::shared_ptr<const Type> { return value_; }

    /// Return the optional key ordering.
    [[nodiscard]] auto ordering() const -> std::optional<Ordering> { return ordering_; }

    [[nodiscard]] auto check_provided(const DataType& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    std::shared_ptr<const Type> key_;
    std::shared_ptr<const Type> value_;
    std::optional<Ordering> ordering_;
};

/**
 * @brief Create a Map type.
 * @param key_type Optional key type.
 * @param value_type Optional value type.
 * @param ordering Optional Ordered or Unordered key ordering.
 * @return A shared pointer to the new immutable type.
 * @throws std::invalid_argument For an ordered map with a specified
 *         non-comparable key type.
 */
export [[nodiscard]] auto make_map(std::shared_ptr<const Type> key_type = nullptr,
                                   std::shared_ptr<const Type> value_type = nullptr,
                                   std::optional<Ordering> ordering = {})
    -> std::shared_ptr<const MapType>;

/// Predefined unconstrained Map.
export [[nodiscard]] auto map() -> std::shared_ptr<const MapType>;

/// Predefined Ordered Map with no key or value types.
export [[nodiscard]] auto ordered_map() -> std::shared_ptr<const MapType>;

/// Predefined Unordered Map with no key or value types.
export [[nodiscard]] auto unordered_map() -> std::shared_ptr<const MapType>;

}  // namespace data
