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
protected:
    using DataType::DataType;
};

}  // namespace data
