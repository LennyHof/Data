module;

#include <string_view>

export module data.type_id;

namespace data {

/**
 * @brief Stable identifiers for the initial types.
 *
 * The order is primitive types, composite types, then categories (FR-002).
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
 * @brief Return the stable short name for an initial type identifier (FR-003).
 * @param id The type identifier.
 * @return The short name, for example "Integer".
 */
export [[nodiscard]] constexpr auto short_name(TypeId id) -> std::string_view {
    switch (id) {
        case TypeId::Integer: return "Integer";
        case TypeId::Float: return "Float";
        case TypeId::String: return "String";
        case TypeId::List: return "List";
        case TypeId::Sequence: return "Sequence";
        case TypeId::Numeric: return "Numeric";
        case TypeId::Collection: return "Collection";
        case TypeId::Sequenceable: return "Sequenceable";
    }
    return "Unknown";
}

}  // namespace data
