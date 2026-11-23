module;

#include <optional>
#include <string>
#include <string_view>

export module data.data_type;

import data.accessor_id;
import data.type_id;
import data.type_level;
import data.compatibility;
import data.type;

namespace data {

/**
 * @brief Abstract base for all primitive and composite data types.
 *
 * A data type is immutable and shares common type state through Type.
 */
export class DataType : public Type {
public:
    static constexpr std::string_view kTypeName = "Data Type";

    /**
     * @brief Check a provided data type against this required data type.
     * @param provided The provided data type.
     * @return A success result, or the first incompatibility found.
     */
    [[nodiscard]] virtual auto check_provided(const DataType& provided) const
        -> CompatibilityResult = 0;

protected:
    DataType(TypeId id, TypeLevel level, bool values_comparable,
             std::optional<AccessorId> accessor_id = std::nullopt);

private:
    [[nodiscard]] auto check_provided_type(const Type& provided) const
        -> CompatibilityResult override;
};

/**
 * @brief Create the failure result for data types of different kinds.
 * @param provided The provided data type.
 * @param required The required data type.
 */
export [[nodiscard]] auto kind_mismatch_result(const DataType& provided, const DataType& required)
    -> CompatibilityResult;

}  // namespace data
