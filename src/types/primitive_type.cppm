export module data.primitive_type;

import data.data_type;
import data.type_id;
import data.type_level;

namespace data {

/**
 * @brief Abstract base for atomic data types (FR-008).
 *
 * Primitive types of different kinds are incompatible.
 */
export class PrimitiveType : public DataType {
protected:
    using DataType::DataType;
};

}  // namespace data
