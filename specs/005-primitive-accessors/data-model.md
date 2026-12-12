# Data Model: Phase 4 Primitive Value Accessors

**Branch**: `005-primitive-accessors` | **Date**: 2026-12-10 | **Spec**: [spec.md](./spec.md)

## Public hierarchy

```text
Accessor
├── Int
├── UInt
└── Float

IntAdaptor
UIntAdaptor
FloatAdaptor
```

Each class has one module. `Accessor` is abstract. The concrete accessor modules
retain shared handles to existing immutable `IntegerType` or `FloatType` objects.
Each concrete accessor exclusively owns zero or one matching adaptor.

## Accessor

| Field / operation | Rule |
|---|---|
| `read_only` | Mutable boolean state that changes only from false to true. |
| `data_type()` | Pure virtual operation returning `std::shared_ptr<const DataType>`. |
| `set_read_only()` | Permanently sets `read_only` to true; repeated calls are harmless. |
| `is_read_only()` | Reports the current state. |
| `ensure_mutable()` | Protected check used before every update; throws with `Unable to update a read-only value.` |

The base has a virtual destructor and protected constructors. It is not default
constructible as a complete object because it is abstract.

## Numeric accessor state

Every concrete accessor contains:

| Field | Type | Rule |
|---|---|---|
| associated type | `std::shared_ptr<const IntegerType>` or `std::shared_ptr<const FloatType>` | Immutable after construction; non-null and Access level. Integer signedness must match the concrete accessor. |
| storage | `std::variant<Value, std::unique_ptr<Adaptor>>` | Exactly one active alternative. The value is always 64 bits. |

### Storage states

```text
Embedded(Value)        -> get returns Value
Provider(Adaptor)      -> get calls Adaptor::get(associated type)
                       -> set calls Adaptor::set(associated type, value)
```

No embedded/provider pair can be active at the same time.

## Concrete accessors

### Int

- Embedded value: `std::int64_t`.
- Direct initial type: predefined `int64()`.
- Provider type: an Access-level `IntegerType` with `IntegerEncoding::Signed`.
- Adaptor: `IntAdaptor`.
- Set/get value: signed 64-bit.
- Valid range: the signed range represented by `IntegerStorage::B8`, `B16`, `B32`,
  or `B64`.

### UInt

- Embedded value: `std::uint64_t`.
- Direct initial type: predefined `uint64()`.
- Provider type: an Access-level `IntegerType` with `IntegerEncoding::Unsigned`.
- Adaptor: `UIntAdaptor`.
- Set/get value: unsigned 64-bit.
- Valid range: zero through the unsigned maximum represented by `IntegerStorage::B8`,
  `B16`, `B32`, or `B64`.

### Float

- Embedded value: `double`.
- Direct initial type: predefined `float64()`.
- Provider type: an Access-level `FloatType`.
- Adaptor: `FloatAdaptor`.
- Set/get value: 64-bit floating point.
- Valid range: finite values from the negative to positive `float` or `double`
  finite maximum, selected by `FloatStorage`.
- Invalid values: NaN, positive infinity, and negative infinity.

## Construction and ownership transitions

| Operation | Embedded source/destination | Provider source/destination |
|---|---|---|
| Direct value construction | Stores initial value | Not available |
| Adaptor construction | Not available | Moves adaptor into accessor |
| Copy construction | Reads value once and creates embedded copy | Reads provider once and creates embedded copy |
| Move construction | Copies current value and preserves read-only state | Moves unique adaptor and preserves read-only state |
| Copy assignment | Validates and replaces embedded value | Validates, then updates destination's existing adaptor |
| Move assignment | Deleted | Deleted |

Copy construction always preserves the associated type and creates a mutable
destination. Copy assignment preserves the destination's associated type and active
storage mode. A moved-from provider-backed source contains no usable provider handle;
its subsequent access is intentionally undefined by this feature.

## Update state machine

For every `set` or copy assignment:

1. Reject if the destination is read-only.
2. Read the candidate source value for copy assignment.
3. Validate the candidate against the destination's associated type.
4. If embedded, replace the embedded value only after validation.
5. If provider-backed, call the existing adaptor exactly once.

Provider update failure propagates unchanged. The model does not promise rollback of
provider state. Provider read failure also propagates unchanged.

## Adaptor contracts

`IntAdaptor` requires:

- `set(const IntegerType&, std::int64_t)`;
- `get(const IntegerType&) const -> std::int64_t`.

`UIntAdaptor` requires:

- `set(const IntegerType&, std::uint64_t)`;
- `get(const IntegerType&) const -> std::uint64_t`.

`FloatAdaptor` requires:

- `set(const FloatType&, double)`;
- `get(const FloatType&) const -> double`.

Each call receives the accessor's unchanged associated type. Implementations are
provider-owned policy and may throw.

## Accessor identifier mapping

The complete order is:

```text
Boolean, Int, UInt, Float, Decimal, ByteString, Utf8String, Date, Time,
ZonedTime, DateTime, ZonedDateTime, YearToMonthDuration,
DayToSecondDuration, List, Set, Map, Sequence
```

Refined conditional mappings:

| Type state | Identifier |
|---|---|
| Access-level Integer, Signed | Int |
| Access-level Integer, Unsigned | UInt |
| Access-level Time, Local | Time |
| Access-level Time, Zoned | ZonedTime |
| Access-level DateTime, Local | DateTime |
| Access-level DateTime, Zoned | ZonedDateTime |
| Compare-level data type or category | absent |

Every other mapping remains unchanged.

## Validation invariants

- Directly constructed accessors are never provider-backed.
- Adaptor-constructed accessors are never embedded.
- A null or Compare-level type cannot produce an accessor.
- `Int` cannot retain an unsigned type; `UInt` cannot retain a signed type.
- A read-only accessor accepts no update, including copy assignment.
- Invalid local updates leave embedded/provider state untouched.
- A copied value is detached from later provider or source changes.
- Public API Doxygen comments do not reference specification identifiers.

