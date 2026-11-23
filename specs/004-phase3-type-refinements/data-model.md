# Data Model: Phase 3 Type System Refinements

**Branch**: `004-phase3-type-refinements` | **Date**: 2026-11-20 | **Spec**: [spec.md](./spec.md)

All complete type objects are immutable, non-copyable, and owned through shared
handles. A concrete factory is the canonical construction path.

## Hierarchy

```text
Type
├── DataType
│   ├── PrimitiveType
│   │   ├── BooleanType
│   │   ├── IntegerType
│   │   ├── FloatType
│   │   ├── DecimalType
│   │   ├── StringType
│   │   ├── DateType
│   │   ├── TimeType
│   │   ├── DateTimeType
│   │   └── DurationType
│   └── CompositeType
│       ├── ListType
│       ├── SetType
│       ├── MapType
│       └── SequenceType
└── DataTypeCategory
    ├── NumericCategory
    ├── CollectionCategory
    └── SequenceableCategory
```

Each class remains in its existing module. `Type` is polymorphic and derives from
`std::enable_shared_from_this<Type>`.

## Common Type entity

| Field / operation | Rule |
|---|---|
| `id` | Immutable `TypeId` for the complete concrete kind. |
| `level` | Immutable `TypeLevel`, calculated during concrete construction exactly as before. |
| `values_comparable` | Immutable flag calculated during concrete construction exactly as before. |
| `accessor_id` | Immutable `std::optional<AccessorId>`; present only for Access-level data types. |
| description cache | Exactly one `DescriptionCache` in `Type`; `std::call_once` retains thread-safe build-once behavior. |
| `describe()` | Returns the cached description produced by virtual `build_description()`. |
| `check_compatibility(required)` | Public entry point; required side dispatches the preserved compatibility rules. |
| `as<T>()` | Returns `std::shared_ptr<const T>` when dynamic hierarchy membership succeeds; otherwise throws with actual and requested names. |

Construction state is initialized in base-to-derived order. Constructors cannot change
common fields after initialization. Direct copying and assignment remain deleted.

## AccessorId

Public module: `data.accessor_id`

```text
Boolean
Integer
Float
Decimal
ByteString
Utf8String
Date
Time
DateTime
YearToMonthDuration
DayToSecondDuration
List
Set
Map
Sequence
```

The value is derived once during construction.

| Concrete data type | Property condition | AccessorId |
|---|---|---|
| Boolean | Access level | Boolean |
| Integer | Access level | Integer |
| Float | Access level | Float |
| Decimal | Access level | Decimal |
| String | Byte encoding | ByteString |
| String | UTF-8 encoding | Utf8String |
| Date | Access level | Date |
| Time | Access level | Time |
| DateTime | Access level | DateTime |
| Duration | Year-to-month group | YearToMonthDuration |
| Duration | Day-to-second group | DayToSecondDuration |
| List | Access level | List |
| Set | Access level | Set |
| Map | Access level | Map |
| Sequence | Access level | Sequence |

Any Compare-level data type returns `std::nullopt`. Every category is Compare level and
stores `std::nullopt`.

## Abstract specializations

### DataType

Derives from `Type`. It retains abstract `check_provided(const DataType&)` for concrete
data-type compatibility and adapts the common required-side dispatch. It has a stable
intermediate requested name: `Data Type`.

### PrimitiveType

Derives from `DataType`; no duplicated state. Stable requested name: `Primitive`.

### CompositeType

Derives from `DataType`; no duplicated state. Stable requested name: `Composite`.

### DataTypeCategory

Derives from `Type`. It retains member enumeration, inclusion rules, and the separate
provided-data-type and provided-category compatibility operations. Its stable
intermediate requested name is `Data Type Category`.

## Factory and predefined handles

For a concrete kind `K`:

- `make_k(...) -> std::shared_ptr<const K>`
- predefined `k(...) -> std::shared_ptr<const K>`
- the result can bind implicitly to `std::shared_ptr<const Type>`
- the result exposes all `K` operations directly
- the result remains immutable (`const` pointee)

Nested element, key, and value properties continue to use
`std::shared_ptr<const Type>`, allowing mixed concrete results without extra
conversions.

## Narrowing state and failures

Valid targets:

- all 16 concrete data-type/category classes;
- `DataType`;
- `PrimitiveType`;
- `CompositeType`;
- `DataTypeCategory`.

`as<T>()` obtains the `Type` owner, verifies `dynamic_cast<const T*>`, and returns an
aliasing pointer to the verified subobject. The owner control block, rather than the
original variable, controls lifetime.

On mismatch, the operation throws `std::invalid_argument`:

```text
Type object's type is [actual TypeId name], not [requested kind].
```

Concrete requested-kind names come from `TypeId`. Intermediate requested-kind names are
the stable names listed above.

## Preserved semantics

No changes are permitted to:

- constructor validation or diagnostics;
- property values and storage;
- Access/Compare level computation;
- description text;
- provided-versus-required compatibility and diagnostic ordering;
- value comparability;
- TypeId names or predefined identities;
- nested element/key/value behavior.

