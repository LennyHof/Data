# Data Model: Phase 2 Type Usability and Expansion

**Branch**: `004-phase2-type-enhancements` | **Date**: 2026-11-16 | **Spec**: [spec.md](./spec.md)

All entities are immutable after construction. `Type` objects are non-copyable, own their
content through `std::unique_ptr`, and circulate as `std::shared_ptr<const Type>` returned
by factory functions. Levels and values-are-comparable flags are computed once in
constructors; descriptions are built once on first use.

## Shared value types

### TypeId (updated enum, module `data.type_id`)

Enumerators in the mandated order; `type_id_name` returns the exact label.

| Order | Enumerator | Stable name | Kind |
|---|---|---|---|
| 0 | Boolean | "Boolean" | Primitive (new) |
| 1 | Integer | "Integer" | Primitive |
| 2 | Float | "Float" | Primitive |
| 3 | Decimal | "Decimal" | Primitive (new) |
| 4 | String | "String" | Primitive |
| 5 | Date | "Date" | Primitive (new) |
| 6 | Time | "Time" | Primitive (new) |
| 7 | DateTime | "DateTime" | Primitive (new) |
| 8 | Duration | "Duration" | Primitive (new) |
| 9 | List | "List" | Composite |
| 10 | Set | "Set" | Composite (new) |
| 11 | Map | "Map" | Composite (new) |
| 12 | Sequence | "Sequence" | Composite |
| 13 | Numeric | "Numeric" | Category |
| 14 | Collection | "Collection" | Category |
| 15 | Sequenceable | "Sequenceable" | Category |

Numeric values may differ from Phase 1; identity is the stable name (FR-002).

### Ordering (new enum, module `data.ordering`)

`Ordered`, `Unordered`; display names "Ordered" / "Unordered". Used by Set (element
ordering) and Map (key ordering).

### TimeMode (new enum, module `data.time_mode`)

`Local`, `Zoned`; display names "Local" / "Zoned". Used by Time and DateTime.

### DurationUnitGroup / DurationResolution (new enums, module `data.duration_type`)

- `DurationUnitGroup`: `YearToMonth`, `DayToSecond`.
- `DurationResolution`, coarsest → finest: `Year`, `Month`, `Day`, `Hour`, `Minute`,
  `Second`, `Millisecond`, `Microsecond`, `Nanosecond`. "Equal or finer" is an
  underlying-value comparison. Year-to-month admits {Year, Month}; day-to-second admits
  {Day .. Nanosecond}.

## Root entity

### Type (updated, module `data.type`)

| Member | Description |
|---|---|
| `id()` | Stable identifier of the contained data type or category. |
| `level()` | Constructor-computed `TypeLevel`. |
| `describe()` | Cached full description; unspecified optionals render as "None". |
| `check_compatibility(required)` / `is_compatible_with(required)` | Provided-vs-required check (unchanged). |
| `values_comparable()` **(new)** | Forwards the contained content's constructor-computed flag (FR-004, FR-005). |
| `as<T>()` **(new)** | Constrained member template. When `T::kTypeId == id()`, returns `const T&` via `static_cast`; otherwise throws `std::invalid_argument` with "Type object's type is [actual], not [requested]." (FR-003). Concepts: `T` must derive from `DataType` or `DataTypeCategory` and expose `static constexpr TypeId kTypeId`. |

## Abstract bases (updated)

### DataType (module `data.data_type`)

Adds a `values_comparable_` flag stored by the protected constructor
(`DataType(TypeId, TypeLevel, bool values_comparable)`) and exposed as
`values_comparable()`. Each concrete class also gains `static constexpr TypeId kTypeId`.

### DataTypeCategory (module `data.data_type_category`)

Same additions as DataType; the level stays `Compare` for all categories, while
`values_comparable_` is per-instance (Collection depends on its constraint).

## Concrete primitive types

Existing Integer, Float, and String are unchanged except: `kTypeId` added, and
values-comparable fixed to `true` (FR-001, FR-004).

### BooleanType (new, module `data.boolean_type`)

| Aspect | Rule |
|---|---|
| Properties | None. |
| Level | Always Access (FR-006). |
| Values comparable | `true`. |
| Compatibility | Any Boolean satisfies any required Boolean; other kinds are incompatible. |
| Factory / predefined | `make_boolean()`; predefined `boolean()`. |

### DecimalType (new, module `data.decimal_type`)

| Aspect | Rule |
|---|---|
| Properties | Optional `precision` (unsigned, 1..65), optional `scale` (unsigned); derived optional `integer_digits = precision − scale`, computed in the constructor when both are defined (FR-007). |
| Normalization | Precision without scale ⇒ scale = 0. After construction, precision and scale are either both defined or both undefined. |
| Validation | precision == 0 ⇒ "A decimal's precision has to be greater than or equal to 1"; scale without precision ⇒ "Must specify a precision when specifying a scale."; scale > precision ⇒ "The scale %1 is greater than the precision %2."; precision > 65 ⇒ "The precision %1 is greater than the maximum precision of 65." |
| Level | Access when precision and scale are both defined; otherwise Compare. |
| Values comparable | `true`. |
| Compatibility (provided vs required) | Required without precision ⇒ compatible. Required with precision, provided without ⇒ incompatible. Both specified ⇒ compatible iff provided precision ≤ required precision and provided scale ≤ required scale (FR-008). |
| Factory / predefined | `make_decimal(precision, scale)`; predefined `decimal()` (unconstrained). |

### DateType (new, module `data.date_type`)

| Aspect | Rule |
|---|---|
| Properties | None. |
| Level | Always Access (FR-009). |
| Values comparable | `true`. |
| Compatibility | Any Date satisfies any required Date. |
| Factory / predefined | `make_date()`; predefined `date()`. |

### TimeType (new, module `data.time_type`)

| Aspect | Rule |
|---|---|
| Properties | Optional `TimeMode` (FR-010). |
| Level | Access when mode specified; otherwise Compare. |
| Values comparable | `true`. |
| Compatibility | Required without mode ⇒ compatible. Required with mode, provided without ⇒ incompatible. Both specified ⇒ compatible iff modes match. |
| Factory / predefined | `make_time(mode)`; predefined `time_type()`, `local_time()`, `zoned_time()`. |

### DateTimeType (new, module `data.date_time_type`)

Same property, level, comparability, and compatibility rules as TimeType (FR-010).
Factory `make_date_time(mode)`; predefined `date_time()`, `local_date_time()`,
`zoned_date_time()`.

### DurationType (new, module `data.duration_type`)

| Aspect | Rule |
|---|---|
| Properties | Optional `DurationUnitGroup`, optional `DurationResolution` (FR-011). |
| Validation | Resolution without group ⇒ "Duration resolution specified without a specified duration unit group."; year-to-month with Day..Nanosecond ⇒ "Duration resolution %1 is not compatible with a year-to-month duration."; day-to-second with Year or Month ⇒ "Duration resolution %1 is not compatible with a day-to-second duration." |
| Level | Access when group specified; otherwise Compare (FR-012). |
| Values comparable | `true`. |
| Compatibility (provided vs required) | Required without group ⇒ compatible. Required with group, provided without ⇒ incompatible. Groups must match. Required resolution unspecified ⇒ compatible; required specified, provided missing ⇒ incompatible; both specified ⇒ compatible iff provided is equal or finer (FR-012). |
| Factory / predefined | `make_duration(group, resolution)`; predefined `duration()`, `year_to_month_duration()`, `day_to_second_duration()` (FR-013). |

## Concrete composite types

Existing List and Sequence are unchanged except: `kTypeId` added; List values-comparable
`true`, Sequence `false` (FR-004).

### SetType (new, module `data.set_type`)

| Aspect | Rule |
|---|---|
| Properties | Optional element type (`std::shared_ptr<const Type>`), optional `Ordering` (FR-014). |
| Validation | Ordered with a specified element type whose values are not comparable ⇒ "An ordered set requires an element type that is comparable, but the specified element type %1 is not supported for comparison." (%1 = element's type ID name). |
| Level | Access iff element type and ordering are specified and the element type's level is Access; otherwise Compare (FR-015). |
| Values comparable | `true` iff ordered, element type specified, and element values comparable (FR-015). |
| Compatibility (provided vs required) | No required constraints ⇒ compatible. Required element type: provided must specify one and it must be recursively compatible (element failures report the nested element position). Required ordering: provided must specify the same ordering. |
| Factory / predefined | `make_set(element_type, ordering)`; predefined `set()`, `ordered_set()`, `unordered_set()` (FR-016). |

### MapType (new, module `data.map_type`)

| Aspect | Rule |
|---|---|
| Properties | Optional key type, optional value type (`std::shared_ptr<const Type>`), optional key `Ordering` (FR-017). |
| Validation | Ordered with a specified key type whose values are not comparable ⇒ "An ordered map requires a key type that is comparable, but the specified key type %1 is not supported for comparison." (%1 = key's type ID name). |
| Level | Access iff key type, value type, and key ordering are all specified and both types' levels are Access; otherwise Compare (FR-018). |
| Values comparable | `true` iff key and value types are specified and both are comparable (FR-018). |
| Compatibility (provided vs required) | No required constraints ⇒ compatible. Each required constraint (key type, value type, key ordering) must be present in the provided type and satisfied: key/value types recursively compatible, ordering equal. |
| Factory / predefined | `make_map(key_type, value_type, ordering)`; predefined `map()`, `ordered_map()`, `unordered_map()` (FR-019). |

## Categories (updated)

All categories keep level Compare and their optional element-type constraint.

| Category | Members (FR-020) | Values comparable (FR-005) | Constraint target (FR-021) |
|---|---|---|---|
| Numeric | Integer, Float, Decimal | `true` | n/a (no element constraint) |
| Collection | List, Set, Map | `true` iff element constraint specified and its values comparable | element type for List and Set; **value type for Map** |
| Sequenceable | List, Sequence, Set, Map | `false` | element type for List, Sequence, Set; **value type for Map** |

A provided member without the applicable nested type does not satisfy a constrained
category. Category-vs-category checks keep the Phase 1 `includes_all` rule over the
expanded member sets (FR-023).

## State transitions

None. Every entity is immutable after construction; invalid definitions never construct
(factories throw `std::invalid_argument` with the mandated text).
