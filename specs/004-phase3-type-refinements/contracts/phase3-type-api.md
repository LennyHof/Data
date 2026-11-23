# Contract: Phase 3 Type API

**Branch**: `004-phase3-type-refinements` | **Date**: 2026-11-20

## Hierarchy contract

These relationships are public compile-time properties:

```text
DataType derives from Type
DataTypeCategory derives from Type
PrimitiveType derives from DataType
CompositeType derives from DataType
every concrete primitive derives from PrimitiveType
every concrete composite derives from CompositeType
every category derives from DataTypeCategory
```

All complete type classes remain non-copyable and expose immutable `const` operations.
Concrete modules continue to expose their own kind-specific properties.

## Common `Type` contract

```cpp
template <type_descendant T>
auto as() const -> std::shared_ptr<const T>;

auto id() const -> TypeId;
auto level() const -> TypeLevel;
auto accessor_id() const -> std::optional<AccessorId>;
auto describe() const -> std::string;
auto values_comparable() const -> bool;
auto check_compatibility(const Type& required) const -> CompatibilityResult;
auto is_compatible_with(const Type& required) const -> bool;
```

`describe()` returns the same text as Phase 2. `Type` owns the only description cache
and guarantees one build for each complete type object.

## Narrowing contract

Valid requested targets:

- concrete classes identified by an existing `TypeId`;
- `DataType`;
- `DataTypeCategory`;
- `PrimitiveType`;
- `CompositeType`.

Examples:

```cpp
std::shared_ptr<const Type> general = data::make_integer(...);
auto integer = general->as<IntegerType>();
auto primitive = general->as<PrimitiveType>();
auto data_type = general->as<DataType>();
```

The same owner control block is retained. The returned handle remains usable after
the original and all other handles are destroyed.

For every mismatch:

```text
Type object's type is [actual], not [requested].
```

The operation throws `std::invalid_argument`. Examples:

- Integer requested as Float: `Type object's type is Integer, not Float.`
- category requested as `DataType`: `Type object's type is Numeric, not Data Type.`
- primitive requested as `Composite`: `Type object's type is Integer, not Composite.`

## Factory and predefined contract

For every concrete kind, the declaration returns its exact concrete pointee:

```cpp
auto make_string(...) -> std::shared_ptr<const StringType>;
auto make_list(...) -> std::shared_ptr<const ListType>;
auto make_numeric() -> std::shared_ptr<const NumericCategory>;

auto utf8_string() -> std::shared_ptr<const StringType>;
auto list() -> std::shared_ptr<const ListType>;
auto numeric() -> std::shared_ptr<const NumericCategory>;
```

The same rule applies to every creation, predefined, and prebuilt accessor. No factory
returns a general `Type` handle.

Concrete handles convert implicitly to `std::shared_ptr<const Type>` for element types,
compatibility checks, descriptions, and other common APIs.

## Accessor identifier contract

`AccessorId` contains exactly:

```text
Boolean, Integer, Float, Decimal, ByteString, Utf8String, Date, Time,
DateTime, YearToMonthDuration, DayToSecondDuration, List, Set, Map, Sequence
```

`Type::accessor_id()` is present exactly for Access-level data types. It is absent for
Compare-level data types and for every category.

| Type condition | Result |
|---|---|
| Access Boolean / Integer / Float / Decimal / Date / Time / DateTime / List / Set / Map / Sequence | Matching kind-named identifier |
| Access String with Byte | ByteString |
| Access String with UTF-8 | Utf8String |
| Access Duration, year-to-month | YearToMonthDuration |
| Access Duration, day-to-second | DayToSecondDuration |
| Compare-level data type | absent |
| Any category | absent |

## Preserved behavior contract

The following Phase 2 contracts remain byte-for-byte or value-for-value unchanged:

- type identities and descriptions;
- property validation and diagnostics;
- level calculation;
- nested compatibility and diagnostic positions;
- values comparability;
- predefined and prebuilt instance behavior;
- shared immutability.

Only these externally visible type shapes change:

- factories and predefined accessors expose the concrete handle type;
- `as<T>()` returns a shared concrete handle instead of a reference;
- `as<T>()` accepts intermediate hierarchy abstractions.
