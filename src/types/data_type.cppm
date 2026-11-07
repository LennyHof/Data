module;

#include <string>

export module data.data_type;

import data.type_id;
import data.type_level;
import data.compatibility;
import data.detail;

namespace data {

/**
 * @brief Abstract base for all primitive and composite data types.
 *
 * A data type is immutable. It stores its level during construction and
 * builds its description once on first request.
 */
export class DataType {
public:
    virtual ~DataType() = default;
    DataType(const DataType&) = delete;
    auto operator=(const DataType&) -> DataType& = delete;

    /// Return the stable identifier of this data type.
    [[nodiscard]] auto id() const -> TypeId { return id_; }

    /// Return the level computed and stored during construction.
    [[nodiscard]] auto level() const -> TypeLevel { return level_; }

    /**
     * @brief Return the complete description.
     *
     * Build and cache the description on first use. Later requests return
     * the cached text.
     */
    [[nodiscard]] auto describe() const -> const std::string&;

    /**
     * @brief Check a provided data type against this required data type.
     * @param provided The provided data type.
     * @return A success result, or the first incompatibility found.
     */
    [[nodiscard]] virtual auto check_provided(const DataType& provided) const
        -> CompatibilityResult = 0;

protected:
    /**
     * @brief Store the identifier and the constructor-computed level.
     * @param id The stable identifier of the concrete data type.
     * @param level The level computed by the concrete constructor.
     */
    DataType(TypeId id, TypeLevel level) : id_(id), level_(level) {}

    /// Format the complete description for this data type.
    [[nodiscard]] virtual auto build_description() const -> std::string = 0;

private:
    TypeId id_;
    TypeLevel level_;
    detail::DescriptionCache cache_;
};

/**
 * @brief Create the failure result for data types of different kinds.
 * @param provided The provided data type.
 * @param required The required data type.
 */
export [[nodiscard]] auto kind_mismatch_result(const DataType& provided, const DataType& required)
    -> CompatibilityResult;

}  // namespace data
