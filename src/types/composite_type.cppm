export module data.composite_type;

import data.data_type;
import data.type_id;
import data.type_level;

namespace data {

/**
 * @brief Abstract base for data types that contain values of another type (FR-014).
 *
 * Composite types of different kinds are incompatible. Element types nest and
 * are compared recursively.
 */
export class CompositeType : public DataType {
protected:
    using DataType::DataType;
};

}  // namespace data
