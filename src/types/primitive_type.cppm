export module data.primitive_type;

import data.data_type;

namespace data {

/**
 * @brief Abstract base for atomic data types.
 *
 * Primitive types of different kinds are incompatible.
 */
export class PrimitiveType : public DataType {
protected:
    using DataType::DataType;
};

}  // namespace data
