module;

#include <string_view>

export module data.type_id;

namespace data {

/**
 * @brief Stable identifiers for the supported types.
 *
 * The enumerators follow the mandated order. Identity is the stable
 * name, not the numeric value; numeric values may change between releases.
 */
export enum class TypeId {
    Boolean,      ///< Primitive true-or-false type.
    Integer,      ///< Primitive integer type.
    Float,        ///< Primitive floating-point type.
    Decimal,      ///< Primitive exact decimal type.
    String,       ///< Primitive string type.
    Date,         ///< Primitive calendar date type.
    Time,         ///< Primitive time-of-day type.
    DateTime,     ///< Primitive combined date and time type.
    Duration,     ///< Primitive elapsed-time type.
    List,         ///< Composite ordered grouping that permits duplicates.
    Set,          ///< Composite grouping of unique values.
    Map,          ///< Composite grouping of key-value pairs with unique keys.
    Sequence,     ///< Composite ordered producer of values.
    Numeric,      ///< Category that contains Integer, Float, and Decimal.
    Collection,   ///< Category that contains List, Set, and Map.
    Sequenceable  ///< Category that contains List, Sequence, Set, and Map.
};

/**
 * @brief Return the stable type ID name for a supported type identifier.
 * @param id The type identifier.
 * @return The type ID name, for example "Integer".
 */
export [[nodiscard]] auto type_id_name(TypeId id) -> std::string_view;

}  // namespace data
