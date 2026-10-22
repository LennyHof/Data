# Data Model: Phase 1 Data Type System

This design describes type metadata only. It does not include runtime values, allocation, schemas, or variable initialization.

## Shared Concepts

### Type

A read-only description of either one concrete data type or one category. It exposes:

- A `TypeIdentity`, unique to every supported concrete type and category.
- A `TypeLevel`, either `Access` or `Compare`.
- Read-only properties appropriate to its identity.

Concrete type descriptions are immutable after successful validated construction. A description cannot be both a concrete data type and a category.

### TypeIdentity

The initial identity order is `Integer`, `Float`, `String`, `List`, `Sequence`, `Numeric`, `Collection`, `Sequenceable`. Preserve this order when assigning stable identity values.

### TypeLevel

- `Access`: a concrete type has enough properties for the level criteria below.
- `Compare`: a partial concrete type or any category.

## Concrete Data Types

| Type | Properties | Access criteria | Validation |
|---|---|---|---|
| Integer | Optional signed/unsigned encoding; optional 8-, 16-, 32-, or 64-bit storage | Both encoding and storage specified | Reject unsupported encodings or widths. |
| Float | Optional 32- or 64-bit storage | Storage specified | Reject unsupported widths. |
| String | Optional Byte/Utf8 encoding; optional storage strategy | Both encoding and storage specified | Utf8 cannot use Fixed Size. Sizes/capacities use encoded bytes. |
| List | Optional element type; optional storage strategy | Storage specified and element type is Access | Storage requires an element type. |
| Sequence | Optional element type | Element type is Access | No additional validation is specified. |

String and List storage strategies are `Fixed Size`, `Fixed Capacity`, `Initial Capacity`, and `Variable Size`. The first three carry a numeric byte/count value as specified by the relevant type; `Variable Size` has no required value. String values measure encoded bytes for both supported encodings.

Required validation messages:

- Utf8 String with Fixed Size: `Fixed-sized storage is unavailable for UTF-8 strings.`
- List with storage and no element type: `List storage is specified, but not value type.`

## Categories

| Category | Membership | Optional element type | Type level |
|---|---|---|---|
| Numeric | Integer, Float | No | Compare |
| Collection | List | Yes | Compare |
| Sequenceable | List, Sequence | Yes | Compare |

## Compatibility

The comparison pair is `(provided, required)`. An omitted required property does not constrain the provided type; a required property omitted by the provided type fails compatibility.

- Different concrete identities are incompatible. Concrete types do not satisfy a required category unless included by its membership.
- A category provided for a required concrete type is incompatible.
- A provided category satisfies a required category only if every member of the provided category is in the required category. If identities match, apply category-specific element rules.
- Integer encodings must match when required. Required storage must be present and at least as wide as provided storage.
- Required Float storage must be present and at least as wide as provided storage.
- Required String properties must be present and match exactly, including storage strategy and its numeric value.
- Required List properties must be present; element types compare recursively, and storage strategy and numeric value match exactly.
- A required Sequence element type requires a provided element type compatible with it.
- Collection and Sequenceable categories compare element types recursively when both specify one.

Provide both a boolean check and an explanation operation. The explanation must deterministically identify the provided and required descriptions and the property or category rule responsible for incompatibility.

## Relationships and Immutability

List and Sequence descriptions may refer to nested type descriptions. Those references are read-only, and recursive comparisons apply the same compatibility rules at each level. Constructors or factories validate all local properties before making a description observable. Accessors expose no mutable references to stored properties.
