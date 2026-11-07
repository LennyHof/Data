# Data Model: Phase 1 Type System

**Branch**: `002-phase1-type-system` | **Date**: 2026-11-06 | **Plan**: [plan.md](./plan.md)

All entities are immutable after construction. There are no state transitions; compatibility
results are computed on request. A `Type` is non-copyable (deleted copy constructor and copy
assignment), owns its single data type or category through `std::unique_ptr`, and is created
only by factory functions that return `std::shared_ptr<const Type>`. Each concrete type
computes and stores its type level during construction. A data type or data type category
computes its description on first request and caches it for later requests. A rejected type
definition throws `std::invalid_argument` with the exact mandated diagnostic and produces no
type; no partially constructed type is observable, and the rejection has no effect on
existing types (FR-030).

## Enumerations

### TypeId (module `data.type_id`)

Stable identifiers for the eight supported types, ordered primitive → composite → category
(FR-002). Each has a stable type ID name — the short name required by FR-003 — returned by
`type_id_name`.

| Value | Kind | Type ID name |
|-------|------|------------|
| `Integer` | Primitive | `Integer` |
| `Float` | Primitive | `Float` |
| `String` | Primitive | `String` |
| `List` | Composite | `List` |
| `Sequence` | Composite | `Sequence` |
| `Numeric` | Category | `Numeric` |
| `Collection` | Category | `Collection` |
| `Sequenceable` | Category | `Sequenceable` |

### TypeLevel (module `data.type_level`)

| Value | Meaning |
|-------|---------|
| `Compare` | Usable for compatibility comparison only (FR-021) |
| `Access` | Fully specified; usable in schemas and variable initialization; implies Compare (FR-021) |

### IntegerEncoding — `Signed`, `Unsigned` (FR-009)

### IntegerStorage — `B8`, `B16`, `B32`, `B64` (FR-009)

### FloatStorage — `B32`, `B64` (FR-010)

### StringEncoding — `Byte`, `Utf8` (FR-011)

### Storage::Mode — `FixedSize`, `FixedCapacity`, `InitialCapacity`, `VariableSize` (FR-011, FR-015)

## Entities

### Storage (module `data.storage`)

Shared storage descriptor for String and List.

| Field | Type | Rules |
|-------|------|-------|
| `mode` | `Storage::Mode` | required |
| `value` | `std::optional<std::size_t>` | required for FixedSize, FixedCapacity, InitialCapacity; must be absent for VariableSize |

- **Validation** (FR-029): A size or capacity value is a count and must be greater than zero;
  a zero value is rejected with `Storage size or capacity must be greater than zero`. A missing
  value for a sized mode is rejected with `Fixed Size storage is specified, but not its size`,
  `Fixed Capacity storage is specified, but not its capacity`, or `Initial Capacity storage is
  specified, but not its capacity` for the respective mode. A present value for VariableSize is
  rejected with `Variable Size storage does not accept a size or capacity value`.
- **Comparison** (clarified rule): two Storage values are compatible only when `mode` and
  `value` are both equal.

### Type (module `data.type`)

Root immutable entity (FR-001). Holds exactly one `DataType` **or** one `DataTypeCategory` —
never both — plus its `TypeId`. Non-copyable: the copy constructor and copy assignment
operator are deleted; instances are created by factory functions, returned as
`std::shared_ptr<const Type>`, and passed around as shared pointers. `Type` exposes no name
accessor; consumers obtain the name with `type_id_name(type->id())`.

| Field | Type | Rules |
|-------|------|-------|
| `id` | `TypeId` | matches the contained data type or category |
| `content` | `std::unique_ptr` to one `DataType` or one `DataTypeCategory` | exactly one alternative, uniquely owned — the content is never shared or copied |

- **Level**: `level()` returns the level computed and stored by the contained concrete type
  during construction; categories store `Compare` (FR-021..023, FR-028).
- **Description** (FR-005): `describe()` returns the complete representation in the exact
  format `TypeIdName(property: value, …)` — FR-005's `ShortName` is the type ID name — with
  properties in the kind-defined order. Unspecified
  optional properties print as `None`. A storage value renders as the mode name followed by its
  numeric value in parentheses when one is defined (for example `Fixed Size(10)`); an element
  type renders as the nested type's full description; Numeric has no properties and renders as
  its type ID name alone. The contained data type or category formats and caches its
  description on first request. Example:
  `List(element type: Integer(encoding: Signed, storage: 32 bits), storage: Fixed Size(10))`.
- **Operations**: `is_compatible_with(required)` → bool; `check_compatibility(required)` →
  `CompatibilityResult` with failure details (FR-006).

### DataType (abstract, module `data.data_type`)

Base for all primitive and composite types. Defines the virtual interface: kind, stored level,
description, and kind-specific compatibility hooks. The description is initialized once on
first use with thread-safe one-time initialization.

### PrimitiveType (abstract, module `data.primitive_type`) — extends DataType

Primitive types of different kinds are incompatible (FR-008).

#### IntegerType (module `data.integer_type`)

| Field | Type | Rules |
|-------|------|-------|
| `encoding` | `std::optional<IntegerEncoding>` | optional |
| `storage` | `std::optional<IntegerStorage>` | optional |

- **Level**: Compute during construction; store `Access` only when both `encoding` and
  `storage` are specified, otherwise store `Compare` (FR-022).
- **Compatibility (provided vs required)** (FR-009): a required property, when specified, must
  be present in the provided type; encodings must match; provided storage width must be ≤
  required storage width. A fully unconstrained required integer accepts any provided integer.

#### FloatType (module `data.float_type`)

| Field | Type | Rules |
|-------|------|-------|
| `storage` | `std::optional<FloatStorage>` | optional |

- **Level**: Compute during construction; store `Access` only when `storage` is specified,
  otherwise store `Compare` (FR-022).
- **Compatibility** (FR-010): unconstrained required float accepts any float; otherwise
  provided storage must be specified and ≤ required storage.

#### StringType (module `data.string_type`)

| Field | Type | Rules |
|-------|------|-------|
| `encoding` | `std::optional<StringEncoding>` | optional |
| `storage` | `std::optional<Storage>` | optional |

- **Validation** (FR-012): `Utf8` encoding with `FixedSize` storage is rejected with
  diagnostic `Fixed-sized storage is unavailable for UTF-8 strings`.
- **Level**: Compute during construction; store `Access` only when both `encoding` and
  `storage` are specified, otherwise store `Compare` (FR-022).
- **Compatibility** (FR-011): required properties must be present in the provided type and
  match; when both specify storage, mode and numeric value must both match.

### CompositeType (abstract, module `data.composite_type`) — extends DataType

Composite types of different kinds are incompatible (FR-014). Element types nest via
`std::shared_ptr<const Type>` and are compared recursively.

#### ListType (module `data.list_type`)

Ordered grouping that may contain duplicates (FR-015).

| Field | Type | Rules |
|-------|------|-------|
| `element_type` | `std::shared_ptr<const Type>` (optional) | any Type |
| `storage` | `std::optional<Storage>` | requires `element_type` when specified |

- **Validation** (FR-017): storage without an element type is rejected with diagnostic
  `List storage is specified, but not element type`.
- **Level** (FR-023): Compute during construction; store `Access` only when `storage` is
  specified and `element_type` is Access-level, otherwise store `Compare`.
- **Compatibility** (FR-016): every specified required property must be present and
  compatible; element types compare recursively; when both specify storage, mode and numeric
  value must both match.

#### SequenceType (module `data.sequence_type`)

| Field | Type | Rules |
|-------|------|-------|
| `element_type` | `std::shared_ptr<const Type>` (optional) | any Type |

- **Level** (FR-023): Compute during construction; store `Access` only when `element_type`
  is specified and Access-level, otherwise store `Compare`.
- **Compatibility** (FR-019): unconstrained required Sequence accepts any Sequence; otherwise
  the provided Sequence must specify an element type compatible with the required one.

### DataTypeCategory (abstract, module `data.data_type_category`)

A nonempty set of data types (FR-027). Every category stores level Compare during
construction (FR-028). The description is initialized once on first use with thread-safe
one-time initialization, like a data type's description.

- **Compatibility rules** (FR-007, FR-027):
  - Required category vs provided concrete type: compatible when the category includes the
    provided type's kind and the provided type satisfies the category's specific rules
    (element constraints).
  - Provided category vs required concrete data type: never compatible.
  - Provided category vs required category: compatible only when every type in the provided
    category is included in the required category and the required category's specific rules
    (element constraints) are satisfied.
  - Element constraint (clarified rule): when the required category specifies an element
    type, every provided type it includes — concrete List/Sequence or an included category —
    must specify a compatible element type; a provided type without an element type is
    incompatible.

#### NumericCategory (module `data.numeric_category`)

- **Members**: Integer, Float (FR-024). No properties.

#### CollectionCategory (module `data.collection_category`)

- **Members**: List (FR-025).

| Field | Type | Rules |
|-------|------|-------|
| `element_type` | `std::shared_ptr<const Type>` (optional) | element constraint |

- **Compatibility**: a specified required element type must be compatible with the element
  type of any provided type the category includes (concrete List or included category); a
  provided type without an element type is incompatible (FR-025).

#### SequenceableCategory (module `data.sequenceable_category`)

- **Members**: List, Sequence (FR-026).

| Field | Type | Rules |
|-------|------|-------|
| `element_type` | `std::shared_ptr<const Type>` (optional) | element constraint |

- **Compatibility**: a specified required element type must be compatible with the element
  type of any provided type the category includes (concrete List/Sequence or included
  category); a provided type without an element type is incompatible (FR-026).

Category membership relations: Collection ⊂ Sequenceable (List ⊂ {List, Sequence}), so a
provided Collection is compatible with a required Sequenceable (subject to element
constraints), but not the reverse.

### CompatibilityResult (module `data.compatibility`)

| Field | Type | Rules |
|-------|------|-------|
| `compatible` | `bool` | overall result |
| `details` | `std::string` | empty when compatible — a successful detailed check reports no diagnostic details; on failure reports the first incompatibility found, containing the FR-005 descriptions of the provided and required types at the failing position and, when the failure occurs within an element type, a statement of the nested element position (FR-006, US2 scenario 8) |

## Predefined (supported) Types

Prebuilt constants whose properties match the predefined forms (FR-013, FR-018, FR-020,
FR-024..026). Each constant is an accessor function returning `std::shared_ptr<const Type>`,
exported from its respective concrete type module — there is no separate supported-types
aggregation module:

| Group | Exported from module | Constants |
|-------|----------------------|-----------|
| Integer | `data.integer_type` | unspecified; signed 8/16/32/64-bit; unsigned 8/16/32/64-bit |
| Float | `data.float_type` | unspecified; 32-bit; 64-bit |
| String | `data.string_type` | unspecified; Byte + VariableSize; UTF-8 + VariableSize |
| List | `data.list_type` | unspecified |
| Sequence | `data.sequence_type` | unspecified |
| Numeric | `data.numeric_category` | unspecified category |
| Collection | `data.collection_category` | unconstrained category |
| Sequenceable | `data.sequenceable_category` | unconstrained category |

## Relationships

```text
Type ──owns exactly one (unique_ptr)──▶ DataType ◀─┬─ PrimitiveType ◀─ IntegerType / FloatType / StringType
      └─or exactly one (unique_ptr)──▶ DataTypeCategory └─ CompositeType ◀─ ListType / SequenceType
DataTypeCategory ◀─ NumericCategory / CollectionCategory / SequenceableCategory
factories / predefined accessors ──▶ shared_ptr<const Type>
ListType / SequenceType / CollectionCategory / SequenceableCategory ──element_type──▶ shared_ptr<const Type> (recursive)
StringType / ListType ──storage──▶ Storage
```
