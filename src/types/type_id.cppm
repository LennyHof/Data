module;

#include <string_view>

export module data.type_id;

namespace data {

/**
 * @brief Stable identifiers for the supported types.
 *
 * The order is primitive types, composite types, then categories.
 */
export enum class TypeId {
    Integer,      ///< Primitive integer type.
    Float,        ///< Primitive floating-point type.
    String,       ///< Primitive string type.
    List,         ///< Composite ordered grouping that permits duplicates.
    Sequence,     ///< Composite ordered producer of values.
    Numeric,      ///< Category that contains Integer and Float.
    Collection,   ///< Category that contains List.
    Sequenceable  ///< Category that contains List and Sequence.
};

/**
 * @brief Return the stable type ID name for a supported type identifier.
 * @param id The type identifier.
 * @return The type ID name, for example "Integer".
 */
export [[nodiscard]] auto type_id_name(TypeId id) -> std::string_view;

}  // namespace data
