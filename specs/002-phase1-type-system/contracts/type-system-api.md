# Contract: Type System Public API (C++23 Modules)

**Branch**: `002-phase1-type-system` | **Date**: 2026-11-06 | **Data model**: [../data-model.md](../data-model.md)

This library exposes its contract as exported C++ module interfaces in namespace `data`.
Consumers `import` the modules below. All exported entities carry Doxygen documentation;
Doxygen comments contain no spec requirement references (such as "FR-006") — those appear
only in implementation comments. The library-internal `data.detail` module is not part of
this contract; consumers never import it. Signatures shown here are the behavioral contract;
implementation-only details are omitted.

## Module `data.type_id`

```cpp
export enum class TypeId {
    Integer, Float, String,          // primitive types
    List, Sequence,                  // composite types
    Numeric, Collection, Sequenceable // data type categories
};

/// Return the stable type ID name for a supported type identifier.
export auto type_id_name(TypeId id) -> std::string_view;
```

- Enumerator order is primitive → composite → category (FR-002; SC-001).
- `type_id_name` returns `"Integer"`, `"Float"`, `"String"`, `"List"`, `"Sequence"`,
  `"Numeric"`, `"Collection"`, `"Sequenceable"` respectively — the stable short names
  required by FR-003.

## Module `data.type_level`

```cpp
export enum class TypeLevel { Compare, Access };
```

- `Access` implies `Compare` capability (FR-021).

## Module `data.storage`

```cpp
export class Storage {
public:
    enum class Mode { FixedSize, FixedCapacity, InitialCapacity, VariableSize };

    /// Create sized storage. @throws std::invalid_argument when the mode/value pairing is invalid.
    Storage(Mode mode, std::optional<std::size_t> value);

    auto mode() const -> Mode;
    auto value() const -> std::optional<std::size_t>;
    friend auto operator==(const Storage&, const Storage&) -> bool; // mode and value both equal
};
```

- FixedSize / FixedCapacity / InitialCapacity require a numeric value; VariableSize forbids
  one (FR-011, FR-015).
- A size or capacity value is a count greater than zero; invalid pairings and zero values
  throw `std::invalid_argument` with the exact FR-029 diagnostics (see the error contract).
- Equality is the compatibility rule for storage: same mode and same numeric value.

## Module `data.compatibility`

```cpp
export struct CompatibilityResult {
    bool compatible;
    std::string details; ///< Empty when compatible; reports the first incompatibility found on failure.
};
```

- Contract for `details` on failure: reports the first incompatibility found, identifying both
  the provided and required type names and the conflicting properties at the failing position,
  including the nested element position when the failure occurs within an element type
  (FR-006; US2 scenario 8; clarification 2026-11-04).

## Module `data.type`

```cpp
export class Type {
public:
    Type(const Type&) = delete;            // types are never copied;
    Type& operator=(const Type&) = delete; // they circulate as shared pointers

    auto id() const -> TypeId;
    auto level() const -> TypeLevel;

    /// Complete representation; unspecified optional properties appear as "None".
    auto describe() const -> std::string;

    /// True when this (provided) type satisfies the required type.
    auto is_compatible_with(const Type& required) const -> bool;

    /// Detailed check; on failure, details report the first incompatibility found at its (possibly nested) position.
    auto check_compatibility(const Type& required) const -> CompatibilityResult;
};
```

Behavioral guarantees:

- A `Type` contains exactly one data type or one category, never both (FR-001), owned
  through `std::unique_ptr`; the content is never shared or copied.
- `Type` exposes no name accessor; obtain the name with `type_id_name(type->id())`.
- `Type` is non-copyable; instances are created only by factory functions and returned as
  `std::shared_ptr<const Type>`.
- Identity, properties, and level never change after construction (US4 scenario 3).
- Each concrete type computes and stores its `TypeLevel` during construction. `level()` then
  returns that immutable value: `Compare` for any category or incompletely specified data
  type, and `Access` only for fully specified data types (FR-021..023, FR-028).
- A data type or category computes its description when first requested, caches it, and
  returns the cached description for later requests. Concurrent first requests initialize
  the cache safely.
- `is_compatible_with(r)` ⇔ `check_compatibility(r).compatible`.

## Factory contracts (concrete type modules)

Concrete types are created through factory functions that return
`std::shared_ptr<const Type>`, never a `Type` object. All factories validate their arguments
and throw `std::invalid_argument` with the exact mandated diagnostic on invalid definitions.

### Module `data.integer_type`

```cpp
export enum class IntegerEncoding { Signed, Unsigned };
export enum class IntegerStorage  { B8, B16, B32, B64 };

export auto make_integer(std::optional<IntegerEncoding> encoding = {},
                         std::optional<IntegerStorage> storage = {})
    -> std::shared_ptr<const Type>;
```

- Compatibility: required-specified properties must exist in the provided type; encodings must
  match; provided width ≤ required width (FR-009).
- Level: Access iff encoding and storage are both specified (FR-022).

### Module `data.float_type`

```cpp
export enum class FloatStorage { B32, B64 };

export auto make_float(std::optional<FloatStorage> storage = {})
    -> std::shared_ptr<const Type>;
```

- Compatibility: unconstrained requirement accepts any float; otherwise provided width ≤
  required width (FR-010). Level: Access iff storage specified (FR-022).

### Module `data.string_type`

```cpp
export enum class StringEncoding { Byte, Utf8 };

export auto make_string(std::optional<StringEncoding> encoding = {},
                        std::optional<Storage> storage = {})
    -> std::shared_ptr<const Type>;
```

- **Throws** `std::invalid_argument("Fixed-sized storage is unavailable for UTF-8 strings")`
  for Utf8 + FixedSize (FR-012).
- Compatibility: required properties present and matching; storage compares by mode and value
  (FR-011). Level: Access iff encoding and storage specified (FR-022).

### Module `data.list_type`

```cpp
export auto make_list(std::shared_ptr<const Type> element_type = nullptr,
                      std::optional<Storage> storage = {})
    -> std::shared_ptr<const Type>;
```

- **Throws** `std::invalid_argument("List storage is specified, but not element type")` when
  storage is specified without an element type (FR-017).
- Compatibility: required properties present and compatible; element types compared
  recursively; storage compares by mode and value (FR-016).
- Level: Access iff storage specified and element type is Access-level (FR-023).

### Module `data.sequence_type`

```cpp
export auto make_sequence(std::shared_ptr<const Type> element_type = nullptr)
    -> std::shared_ptr<const Type>;
```

- Compatibility: unconstrained requirement accepts any Sequence; otherwise provided element
  type must satisfy the required element type (FR-019).
- Level: Access iff element type is specified and Access-level (FR-023).

### Category modules

```cpp
// module data.numeric_category
export auto make_numeric() -> std::shared_ptr<const Type>;        // contains Integer, Float (FR-024)

// module data.collection_category
export auto make_collection(
    std::shared_ptr<const Type> element_type = nullptr)
    -> std::shared_ptr<const Type>;                               // contains List (FR-025)

// module data.sequenceable_category
export auto make_sequenceable(
    std::shared_ptr<const Type> element_type = nullptr)
    -> std::shared_ptr<const Type>;                               // contains List, Sequence (FR-026)
```

- Every category is nonempty and reports `Compare` (FR-027, FR-028).
- Required category vs provided concrete type: compatible iff the category includes that kind
  and the provided type satisfies the category's element constraint, when specified; a
  provided category never satisfies a concrete required data type (FR-007).
- Category vs category: compatible iff the provided member set ⊆ the required member set and
  the required category's element constraint, when specified, is satisfied (FR-025..027).
- Element constraint (clarification 2026-11-04): a required element type applies to every
  provided type the category includes — concrete List/Sequence or an included category; a
  provided type without an element type is incompatible.

## Predefined type constants (exported from concrete type modules)

Predefined/prebuilt constants are exported as accessor functions returning
`std::shared_ptr<const Type>` from their respective concrete type modules — no separate
supported-types aggregation module exists. Every call returns the same shared instance.
Exact names fixed at implementation; forms fixed here (FR-013, FR-018, FR-020, FR-024..026):

| Module | Constant group | Form |
|--------|----------------|------|
| `data.integer_type` | `integer()` | no properties |
| `data.integer_type` | `int8()/int16()/int32()/int64()` | Signed + B8/B16/B32/B64 |
| `data.integer_type` | `uint8()/uint16()/uint32()/uint64()` | Unsigned + B8/B16/B32/B64 |
| `data.float_type` | `floating()` | no properties |
| `data.float_type` | `float32()/float64()` | B32 / B64 |
| `data.string_type` | `string()` | no properties |
| `data.string_type` | `byte_string()` | Byte + VariableSize |
| `data.string_type` | `utf8_string()` | Utf8 + VariableSize |
| `data.list_type` | `list()` | no properties |
| `data.sequence_type` | `sequence()` | no properties |
| `data.numeric_category` | `numeric()` | unspecified Numeric category |
| `data.collection_category` | `collection()` | unconstrained Collection category |
| `data.sequenceable_category` | `sequenceable()` | unconstrained Sequenceable category |

## Description contract (`Type::describe()`)

- Includes every property of the contained data type or category (FR-005).
- The exact format is `TypeIdName(property: value, …)` — FR-005's `ShortName` is the type ID
  name — with properties in the kind-defined order: Integer — encoding, storage; Float —
  storage; String — encoding, storage; List — element type, storage; Sequence — element type;
  Collection and Sequenceable — element type; Numeric has no properties and renders as its
  type ID name alone (FR-005).
- A storage value renders as the mode name, followed by its numeric value in parentheses when
  one is defined (for example `Fixed Size(10)`); an element type renders as the nested type's
  full description. Example:
  `List(element type: Integer(encoding: Signed, storage: 32 bits), storage: Fixed Size(10))`.
- Unspecified optional properties render as the literal `None`.
- Uses stable type ID names for type identification (FR-003; US4).
- A data type or category formats its description on first request and reuses the cached
  result afterward. Initialization is safe when multiple threads request the description at
  the same time.

## Error contract

| Condition | Behavior |
|-----------|----------|
| UTF-8 string with FixedSize storage | `std::invalid_argument`: `Fixed-sized storage is unavailable for UTF-8 strings` |
| List storage without element type | `std::invalid_argument`: `List storage is specified, but not element type` |
| Zero storage size or capacity value | `std::invalid_argument`: `Storage size or capacity must be greater than zero` |
| Fixed Size storage without a value | `std::invalid_argument`: `Fixed Size storage is specified, but not its size` |
| Fixed Capacity storage without a value | `std::invalid_argument`: `Fixed Capacity storage is specified, but not its capacity` |
| Initial Capacity storage without a value | `std::invalid_argument`: `Initial Capacity storage is specified, but not its capacity` |
| Variable Size storage with a value | `std::invalid_argument`: `Variable Size storage does not accept a size or capacity value` |

A rejected definition produces no type: no partially constructed type is observable, and the
rejection has no effect on existing types (FR-030).
