# Contract: Phase 2 Type System Public API

**Branch**: `004-phase2-type-enhancements` | **Date**: 2026-11-16 | **Spec**: [spec.md](../spec.md)

This contract defines the public API surface this feature adds to the `data_library`
static library, in `namespace data`. Phase 1 contracts in
[002-phase1-type-system/contracts/](../../002-phase1-type-system/contracts/) remain in
force; every existing entry point keeps its signature and observable behavior (FR-001).
Rules referenced below are detailed in [data-model.md](../data-model.md).

All factories and predefined accessors return `std::shared_ptr<const Type>`. All invalid
definitions throw `std::invalid_argument` carrying the exact mandated diagnostic with
`%1`/`%2` substituted.

## Updated module `data.type_id`

```c++
export enum class TypeId { Boolean, Integer, Float, Decimal, String, Date, Time,
                           DateTime, Duration, List, Set, Map, Sequence,
                           Numeric, Collection, Sequenceable };
export auto type_id_name(TypeId id) -> std::string_view;  // exact stable names
```

- `type_id_name` returns the exact label for all 16 identifiers (FR-002, SC-001).
- Numeric enumerator values are not part of the contract; the names are.

## Updated module `data.type`

```c++
export class Type {
    // ... Phase 1 members unchanged ...
    auto values_comparable() const -> bool;                       // FR-004, FR-005
    template <concrete_content T> auto as() const -> const T&;    // FR-003
};
```

- `as<T>()`: `T` is a concrete data type or category class (constrained by concepts
  requiring derivation from `DataType`/`DataTypeCategory` and a `static constexpr TypeId
  kTypeId`). Match ⇒ returns the contained `const T&`. Mismatch ⇒ throws
  `std::invalid_argument` with exactly:
  `Type object's type is [actual], not [requested].`
  where `[actual]`/`[requested]` are stable type ID names (SC-006).
- `values_comparable()`: returns the contained content's flag per the comparability
  matrix in the data model (SC-004).
- Every concrete data type and category class exports `static constexpr TypeId kTypeId`.

## New module `data.ordering`

```c++
export enum class Ordering { Ordered, Unordered };
export auto ordering_name(Ordering ordering) -> std::string_view;  // "Ordered", "Unordered"
```

## New module `data.time_mode`

```c++
export enum class TimeMode { Local, Zoned };
export auto time_mode_name(TimeMode mode) -> std::string_view;     // "Local", "Zoned"
```

## New module `data.boolean_type` (FR-006)

```c++
export class BooleanType final : public PrimitiveType { /* no properties */ };
export auto make_boolean() -> std::shared_ptr<const Type>;
export auto boolean() -> std::shared_ptr<const Type>;   // predefined, unconstrained
```

## New module `data.decimal_type` (FR-007, FR-008)

```c++
export class DecimalType final : public PrimitiveType {
    auto precision() const -> std::optional<unsigned int>;
    auto scale() const -> std::optional<unsigned int>;
    auto integer_digits() const -> std::optional<unsigned int>;  // precision − scale
};
export auto make_decimal(std::optional<unsigned int> precision = {},
                         std::optional<unsigned int> scale = {})
    -> std::shared_ptr<const Type>;
export auto decimal() -> std::shared_ptr<const Type>;   // predefined, unconstrained
```

- Diagnostics (exact text): precision 0; scale without precision; scale > precision
  (`%1` = scale, `%2` = precision); precision > 65 (`%1` = precision). See data model.

## New module `data.date_type` (FR-009)

```c++
export class DateType final : public PrimitiveType { /* no properties */ };
export auto make_date() -> std::shared_ptr<const Type>;
export auto date() -> std::shared_ptr<const Type>;      // predefined, unconstrained
```

## New module `data.time_type` (FR-010)

```c++
export class TimeType final : public PrimitiveType {
    auto mode() const -> std::optional<TimeMode>;
};
export auto make_time(std::optional<TimeMode> mode = {}) -> std::shared_ptr<const Type>;
export auto time_type() -> std::shared_ptr<const Type>;   // predefined, no mode
export auto local_time() -> std::shared_ptr<const Type>;  // predefined, Local
export auto zoned_time() -> std::shared_ptr<const Type>;  // predefined, Zoned
```

## New module `data.date_time_type` (FR-010)

```c++
export class DateTimeType final : public PrimitiveType {
    auto mode() const -> std::optional<TimeMode>;
};
export auto make_date_time(std::optional<TimeMode> mode = {}) -> std::shared_ptr<const Type>;
export auto date_time() -> std::shared_ptr<const Type>;        // predefined, no mode
export auto local_date_time() -> std::shared_ptr<const Type>;  // predefined, Local
export auto zoned_date_time() -> std::shared_ptr<const Type>;  // predefined, Zoned
```

## New module `data.duration_type` (FR-011, FR-012, FR-013)

```c++
export enum class DurationUnitGroup { YearToMonth, DayToSecond };
export enum class DurationResolution { Year, Month, Day, Hour, Minute, Second,
                                       Millisecond, Microsecond, Nanosecond };
export auto unit_group_name(DurationUnitGroup group) -> std::string_view;
export auto resolution_name(DurationResolution resolution) -> std::string_view;
export class DurationType final : public PrimitiveType {
    auto unit_group() const -> std::optional<DurationUnitGroup>;
    auto resolution() const -> std::optional<DurationResolution>;
};
export auto make_duration(std::optional<DurationUnitGroup> group = {},
                          std::optional<DurationResolution> resolution = {})
    -> std::shared_ptr<const Type>;
export auto duration() -> std::shared_ptr<const Type>;                // predefined, unconstrained
export auto year_to_month_duration() -> std::shared_ptr<const Type>;  // predefined, group only
export auto day_to_second_duration() -> std::shared_ptr<const Type>;  // predefined, group only
```

- Diagnostics (exact text): resolution without group; group-incompatible resolution
  (`%1` = resolution name). See data model.

## New module `data.set_type` (FR-014, FR-015, FR-016)

```c++
export class SetType final : public CompositeType {
    auto element_type() const -> std::shared_ptr<const Type>;
    auto ordering() const -> std::optional<Ordering>;
};
export auto make_set(std::shared_ptr<const Type> element_type = nullptr,
                     std::optional<Ordering> ordering = {})
    -> std::shared_ptr<const Type>;
export auto set() -> std::shared_ptr<const Type>;            // predefined, unconstrained
export auto ordered_set() -> std::shared_ptr<const Type>;    // predefined, Ordered, no element type
export auto unordered_set() -> std::shared_ptr<const Type>;  // predefined, Unordered, no element type
```

- Diagnostic (exact text): ordered set with non-comparable specified element type
  (`%1` = element's type ID name).

## New module `data.map_type` (FR-017, FR-018, FR-019)

```c++
export class MapType final : public CompositeType {
    auto key_type() const -> std::shared_ptr<const Type>;
    auto value_type() const -> std::shared_ptr<const Type>;
    auto ordering() const -> std::optional<Ordering>;
};
export auto make_map(std::shared_ptr<const Type> key_type = nullptr,
                     std::shared_ptr<const Type> value_type = nullptr,
                     std::optional<Ordering> ordering = {})
    -> std::shared_ptr<const Type>;
export auto map() -> std::shared_ptr<const Type>;            // predefined, unconstrained
export auto ordered_map() -> std::shared_ptr<const Type>;    // predefined, Ordered, no key/value types
export auto unordered_map() -> std::shared_ptr<const Type>;  // predefined, Unordered, no key/value types
```

- Diagnostic (exact text): ordered map with non-comparable specified key type
  (`%1` = key's type ID name).

## Updated category modules (FR-020, FR-021, FR-023)

Signatures are unchanged from Phase 1; behavior expands:

- `data.numeric_category`: members = {Integer, Float, Decimal}.
- `data.collection_category`: members = {List, Set, Map}; element constraint checks the
  element type of List and Set and the **value type** of Map.
- `data.sequenceable_category`: members = {List, Sequence, Set, Map}; same constraint
  dispatch as Collection.

## Contract tests (observable behaviors to verify)

1. All 16 `type_id_name` results match the mandated labels (SC-001).
2. Phase 1 regression: existing Integer/Float/String/List/Sequence creation, description,
   level, predefined forms, and compatibility results are unchanged (SC-002).
3. `as<T>()` returns content for all 16 matching kinds and throws the exact mismatch
   message for representative mismatches (SC-006).
4. `values_comparable()` matches the full matrix for every concrete type and category,
   including constraint-dependent Set, Map, and Collection cases (SC-004).
5. Every valid/invalid Decimal, Time, DateTime, Duration, Set, and Map case produces the
   specified properties, levels, compatibility decisions, or exact diagnostics (SC-003),
   including boundary precisions 1, 65, and 66 and the full duration group/resolution
   matrix.
6. Category membership and constrained-category checks match the expanded member sets,
   including the Map value-type rule (SC-005).
7. All 18 new predefined accessors return the exact documented forms (FR-022).
