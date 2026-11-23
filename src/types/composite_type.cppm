module;

#include <string_view>

export module data.composite_type;

import data.data_type;

namespace data {

/**
 * @brief Abstract base for data types that contain values of another type.
 *
 * Composite types of different kinds are incompatible. Element types nest and
 * are compared recursively.
 */
export class CompositeType : public DataType {
public:
    static constexpr std::string_view kTypeName = "Composite";

protected:
    using DataType::DataType;
};

}  // namespace data
