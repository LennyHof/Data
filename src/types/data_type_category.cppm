module;

#include <algorithm>
#include <span>
#include <string>

export module data.data_type_category;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.data_type;

namespace data {

/**
 * @brief Abstract base for a nonempty set of data types (FR-027).
 *
 * A category is immutable and always reports the Compare level (FR-028).
 */
export class DataTypeCategory {
public:
    virtual ~DataTypeCategory() = default;
    DataTypeCategory(const DataTypeCategory&) = delete;
    auto operator=(const DataTypeCategory&) -> DataTypeCategory& = delete;

    /// Return the stable identifier of this category.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Every category reports the Compare level (FR-028).
    [[nodiscard]] auto level() const -> TypeLevel { return TypeLevel::Compare; }

    /// Return the complete FR-005 description. Build and cache it on first use.
    [[nodiscard]] auto describe() const -> const std::string& {
        return cache_.get([this] { return build_description(); });
    }

    /// List the data type kinds this category represents.
    [[nodiscard]] virtual auto members() const -> std::span<const TypeId> = 0;

    /// True when this category represents the given kind.
    [[nodiscard]] auto includes(TypeId kind) const -> bool {
        auto member_kinds = members();
        return std::ranges::find(member_kinds, kind) != member_kinds.end();
    }

    /// True when this category represents every kind of the other category (FR-027).
    [[nodiscard]] auto includes_all(const DataTypeCategory& other) const -> bool {
        return std::ranges::all_of(other.members(),
                                   [this](TypeId kind) { return includes(kind); });
    }

    /**
     * @brief Check a provided concrete data type against this required category (FR-007).
     * @param provided The provided data type.
     */
    [[nodiscard]] virtual auto check_provided_data_type(const DataType& provided) const
        -> CompatibilityResult = 0;

    /**
     * @brief Check a provided category against this required category (FR-027).
     * @param provided The provided category.
     */
    [[nodiscard]] virtual auto check_provided_category(const DataTypeCategory& provided) const
        -> CompatibilityResult = 0;

protected:
    explicit DataTypeCategory(TypeId id) : id_(id) {}

    /// Format the complete FR-005 description for this category.
    [[nodiscard]] virtual auto build_description() const -> std::string = 0;

private:
    TypeId id_;
    DescriptionCache cache_;
};

}  // namespace data
