# Data Model: Phase 5 Typed Values

**Branch**: `006-typed-values` | **Date**: 2026-12-18 | **Spec**: [spec.md](./spec.md)

## Public model

```text
Accessor
├── Int
├── UInt
└── Float

Value
└── owns one std::unique_ptr<Accessor>

C++ numeric type --data_type_for<T>()--> predefined DataType
```

`Value` adds ownership and polymorphic dispatch. It does not own a second value
or provider state. The selected concrete accessor remains the authority for
embedded/adaptor storage, read-only state, range validation, and provider calls.

## Value

| Field / operation | Rule |
|---|---|
| `accessor_` | A non-null, exclusively owned `Accessor` for every usable `Value`. |
| default construction | Unavailable because no concrete accessor can be inferred. |
| `data_type()` | Returns the exact data type exposed by the contained accessor. |
| copy construction | Creates an independent concrete copy selected by the source identifier. |
| move construction | Transfers `accessor_`; the moved-from value is not used. |
| accessor move construction | Takes ownership of a supported initialized concrete accessor. |
| data-type construction | Validates and creates a zero-initialized supported accessor. |
| C++ value construction | Maps the exact C++ type, constructs by data type, then uses normal concrete validation. |
| copy assignment | Retains destination type/storage and delegates only when identifiers match. |
| move assignment | Deleted. |
| `as<T>()` | Identifier-checked access to a supported concrete accessor reference. |

## Supported C++ mappings

| C++ type | Predefined data type | Concrete accessor |
|---|---|---|
| `std::int8_t` | `int8()` | `Int` |
| `std::int16_t` | `int16()` | `Int` |
| `std::int32_t` | `int32()` | `Int` |
| `std::int64_t` | `int64()` | `Int` |
| `std::uint8_t` | `uint8()` | `UInt` |
| `std::uint16_t` | `uint16()` | `UInt` |
| `std::uint32_t` | `uint32()` | `UInt` |
| `std::uint64_t` | `uint64()` | `UInt` |
| `std::float32_t` | `float32()` | `Float` |
| `std::float64_t` | `float64()` | `Float` |

The mapped handle is part of the observable identity. It is not replaced by a
wider 64-bit predefined type during direct construction.

## Concrete accessor extensions

Each supported accessor adds:

| Accessor | Type-directed input | Initial embedded value | Static identifier |
|---|---|---|---|
| `Int` | `std::shared_ptr<const IntegerType>` | signed zero | `AccessorId::Int` |
| `UInt` | `std::shared_ptr<const IntegerType>` | unsigned zero | `AccessorId::UInt` |
| `Float` | `std::shared_ptr<const FloatType>` | floating zero | `AccessorId::Float` |

Type-directed constructors preserve the supplied shared type handle and remain
embedded. They reject invalid level and signedness conditions before the
constructor completes.

## Construction validation order

### From a data type

1. Reject a null data type as not Access level.
2. Reject a non-Access level.
3. Reject a missing accessor identifier.
4. Reject an identifier outside `Int`, `UInt`, and `Float`.
5. Select the concrete type constructor.
6. Let the concrete constructor validate integer signedness and initialize zero.
7. Publish exclusive ownership.

### From a C++ numeric value

1. Select the exact compile-time `data_type_for<T>()`.
2. Construct the zero-initialized accessor with that exact type.
3. Set the supplied value through the concrete accessor.
4. Let range or finite-value validation complete.
5. Publish exclusive ownership only on success.

### From a concrete accessor

1. Accept only the supported concrete accessor concept.
2. Move the initialized accessor into a unique owner.
3. Preserve its associated type, active storage mode, value, and read-only state.

## Copy and move transitions

| Operation | Embedded source | Provider-backed source |
|---|---|---|
| `Value` copy construction | Concrete copy creates a mutable embedded snapshot | Concrete copy reads once and creates a mutable embedded snapshot |
| `Value` move construction | Transfers the owner and retained embedded state | Transfers unique provider ownership without a provider read |
| matching copy assignment | Concrete assignment updates destination embedded state | Concrete assignment updates destination provider through existing checks |
| unlike copy assignment | No accessor read or update | No provider read or update |

Copy construction follows the existing concrete copy rules. It preserves the
source type and current value while producing the concrete copy required by that
accessor. Move construction preserves the complete contained state.

## Assignment state machine

For `destination = source`:

1. Obtain and compare both contained accessor identifiers.
2. If different, throw `std::invalid_argument` with the source and destination
   data types and preserve the destination.
3. Select the matching concrete accessor kind.
4. Invoke `destination_accessor = source_accessor`.
5. Reuse the concrete accessor's read-only check, source read, range/finite
   validation, and destination storage behavior.

No part of this flow replaces the destination type or provider. A failed local
validation leaves the destination's prior value unchanged. Provider failure
propagates with the provider's established state guarantees.

## Narrowing

| Request | Mutable wrapper | Immutable wrapper |
|---|---|---|
| matching `as<T>()` | `T&` | `const T&` |
| unlike `as<T>()` | throws exact mismatch diagnostic | throws exact mismatch diagnostic |

Before casting, the requested static accessor identifier must equal the
contained data type's identifier. The returned reference observes the same
ownership and concrete behavior as the owned object.

## Validation invariants

- A usable `Value` never has a null accessor.
- A `Value` never owns a second value or a separate provider copy.
- A direct C++ value retains its exact mapped predefined type.
- An unsupported identifier is never interpreted as a numeric accessor.
- Type-only accessors are zero initialized, Access-level, and embedded.
- Copy assignment cannot change destination type or storage mode.
- A read-only destination rejects assignment before the source provider is read.
- A provider exception is neither caught nor translated by `Value`.
- A moved-from `Value` has no supported inspection or update behavior.
- Public `as<T>()` references do not extend ownership.
