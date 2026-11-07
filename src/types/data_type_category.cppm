module;

#include <span>
#include <string>

export module data.data_type_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;
import data.detail;

namespace data {

/**
 * @brief Abstract base for a nonempty set of data types.
 *
 * A category is immutable and always reports the Compare level. It builds
 * its description once on first request.
 */
export class DataTypeCategory {
public:
    virtual ~DataTypeCategory() = default;
    DataTypeCategory(const DataTypeCategory&) = delete;
    auto operator=(const DataTypeCategory&) -> DataTypeCategory& = delete;

    /// Return the stable identifier of this category.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Return the Compare level stored during construction.
    [[nodiscard]] auto level() const -> TypeLevel { return level_; }

    /**
     * @brief Return the complete description.
     *
     * Build and cache the description on first use. Later requests return
     * the cached text.
     */
    [[nodiscard]] auto describe() const -> const std::string&;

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
     * @brief Store the identifier and the Compare level.
     * @param id The stable identifier of the concrete category.
     */
    explicit DataTypeCategory(TypeId id) : id_(id), level_(TypeLevel::Compare) {}

    /// Format the complete description for this category.
    [[nodiscard]] virtual auto build_description() const -> std::string = 0;

private:
    TypeId id_;
    TypeLevel level_;
    detail::DescriptionCache cache_;
};

}  // namespace data
