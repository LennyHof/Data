module;

#include <array>
#include <memory>
#include <span>
#include <string>

export module data.collection_category;

import data.type_id;
import data.compatibility;
import data.data_type;
import data.data_type_category;
import data.type;

namespace data {

/**
 * @brief Collection category: contains List, Set, and Map, with an optional
 *        element-type constraint.
 *
 * The constraint checks the element type of a List or Set and the value type
 * of a Map.
 */
export class CollectionCategory final : public DataTypeCategory {
public:
    /// Stable identifier of this concrete category; used by Type::as.
    static constexpr TypeId kTypeId = TypeId::Collection;

    /**
     * @brief Create a Collection category.
     * @param element_type Optional required element type constraint.
     */
    explicit CollectionCategory(std::shared_ptr<const Type> element_type = nullptr);

    /// Return the optional element type constraint.
    [[nodiscard]] auto element_type() const -> std::shared_ptr<const Type> { return element_; }

    [[nodiscard]] auto members() const -> std::span<const TypeId> override;

    [[nodiscard]] auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult override;

    [[nodiscard]] auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult override;

private:
    [[nodiscard]] auto build_description() const -> std::string override;

    static constexpr std::array<TypeId, 3> kMembers{TypeId::List, TypeId::Set, TypeId::Map};

    std::shared_ptr<const Type> element_;
};

/**
 * @brief Create a Collection category type.
 * @param element_type Optional required element type constraint.
 * @return A shared pointer to the new immutable type.
 */
export [[nodiscard]] auto make_collection(std::shared_ptr<const Type> element_type = nullptr)
    -> std::shared_ptr<const CollectionCategory>;

/// Predefined unconstrained Collection category.
export [[nodiscard]] auto collection() -> std::shared_ptr<const CollectionCategory>;

}  // namespace data
