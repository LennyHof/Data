export module data.type_level;

namespace data {

/**
 * @brief The capability level of a type (FR-021).
 *
 * Access implies Compare. Only Access-level data types are usable in schemas
 * and variable initialization.
 */
export enum class TypeLevel {
    Compare,  ///< Usable for compatibility comparison only.
    Access    ///< Fully specified; usable in schemas and variable initialization.
};

}  // namespace data
