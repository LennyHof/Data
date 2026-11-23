module;

#include <span>
#include <optional>
#include <string>
#include <string_view>

export module data.data_type_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.type;

namespace data {

/**
 * @brief Abstract base for a nonempty set of data types.
 *
 * A category is immutable and always reports the Compare level.
 */
export class DataTypeCategory : public Type {
public:
    static constexpr std::string_view kTypeName = "Data Type Category";

    /// List the data type kinds this category represents.
    [[nodiscard]] virtual auto members() const -> std::span<const TypeId> = 0;

    /// True when this category represents the given kind.
    [[nodiscard]] auto includes(TypeId kind) const -> bool;

    /// True when this category represents every kind of the other category.
    [[nodiscard]] auto includes_all(const DataTypeCategory& other) const -> bool;

    /**
     * @brief Check a provided concrete data type against this required category.
     * @param provided The provided data type.
     */
    [[nodiscard]] virtual auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult = 0;

    /**
     * @brief Check a provided category against this required category.
     * @param provided The provided category.
     */
    [[nodiscard]] virtual auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult = 0;

protected:
    /**
     * @brief Store the identifier, the Compare level, and the comparability flag.
     * @param id The stable identifier of the concrete category.
     * @param values_comparable True when values of the concrete category
     *        support comparison; computed by the concrete constructor.
     */
    DataTypeCategory(TypeId id, bool values_comparable)
        : Type(id, TypeLevel::Compare, values_comparable, std::nullopt) {}

private:
    [[nodiscard]] auto check_provided_type(const Type& provided) const
        -> CompatibilityResult override;
};

}  // namespace data
