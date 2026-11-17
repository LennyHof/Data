# Research: Phase 2 Type Usability and Expansion

**Branch**: `004-phase2-type-enhancements` | **Date**: 2026-11-16 | **Spec**: [spec.md](./spec.md)

No NEEDS CLARIFICATION markers remain in the Technical Context. The stack, module layout,
and testing approach carry over from Phase 1 (see
[002-phase1-type-system/plan.md](../002-phase1-type-system/plan.md)). The decisions below
resolve the design unknowns that the new requirements introduce.

## D1. Generic `as<T>()` accessor on `Type`

- **Decision**: Add a constrained member template `as<T>()` to `Type` that returns
  `const T&`. Every concrete data type and category class exposes
  `static constexpr TypeId kTypeId`. Two concepts select the content kind:
  `concrete_data_type` (derived from `DataType`, has `kTypeId`) and
  `concrete_category` (derived from `DataTypeCategory`, has `kTypeId`). `as<T>()`
  compares `T::kTypeId` with the type object's identifier; on a match it
  `static_cast`s the stored pointer to `const T*`; on a mismatch it throws
  `std::invalid_argument` with the exact text
  `Type object's type is [actual], not [requested].` built from `type_id_name`.
- **Rationale**: Each concrete class has exactly one unique `TypeId`, so an identifier
  match proves the dynamic type and makes `static_cast` safe without RTTI cost. A member
  template in `data.type` needs no imports of concrete modules — `T` is supplied at the
  caller's site where the concrete module is already imported. Concepts give a clear
  compile-time error for non-concrete arguments, which follows the "use concepts whenever
  applicable" instruction. `std::invalid_argument` matches the Phase 1 convention for
  mandated diagnostics.
- **Alternatives considered**: `dynamic_cast` + `typeid` (needs RTTI, duplicates the
  TypeId knowledge, slower); a `std::variant` visitor API (forces callers to handle all
  16 kinds); returning `const T*` with `nullptr` on mismatch (spec mandates an exception
  with the exact message); a custom exception class (no added value over the existing
  `std::invalid_argument` convention).

## D2. Values-are-comparable representation

- **Decision**: Store a `values_comparable` flag in `DataType` and `DataTypeCategory`
  alongside the level, computed once by each concrete constructor and exposed as
  `values_comparable()` on the bases and on `Type`. Fixed answers per kind: Integer,
  Float, Decimal, String, Boolean, Date, Time, DateTime, Duration, and List are `true`;
  Sequence is `false`. Set computes `ordered && element specified && element comparable`;
  Map computes `key and value specified && both comparable`. Numeric is `true`;
  Sequenceable is `false`; Collection computes `element constraint specified && its
  values comparable`.
- **Rationale**: Comparability never changes after construction (types are immutable),
  so a constructor-computed flag mirrors the existing constructor-computed level and
  keeps queries O(1). Set and Map constructors already need the element/key
  comparability answer to validate the ordered-but-not-comparable rejections, so the
  flag is available at the right time for free.
- **Alternatives considered**: a pure-virtual `values_comparable()` recomputed per call
  (recomputes nested answers and diverges from the constructor-computed-level pattern);
  a free function switching on `TypeId` (cannot answer instance-dependent Set/Map/
  Collection rules).

## D3. TypeId renumbering and stable names

- **Decision**: Rewrite the `TypeId` enumerator list in the exact mandated order
  (Boolean, Integer, Float, Decimal, String, Date, Time, DateTime, Duration, List, Set,
  Map, Sequence, Numeric, Collection, Sequenceable) and extend `type_id_name` to return
  the exact listed label for each. Existing enumerators keep their names, so all Phase 1
  source references compile unchanged.
- **Rationale**: The clarification session confirmed numeric values may change;
  identifier identity is the stable name. Reordering the single enum is simpler than
  preserving Phase 1 values and appending, and it keeps the declaration order equal to
  the documented order.
- **Alternatives considered**: appending new enumerators after the Phase 1 ones
  (preserves numeric values nobody depends on, but breaks the mandated order); explicit
  fixed values per enumerator (adds noise with no consumer).

## D4. Shared `Ordering` and `TimeMode` enums

- **Decision**: Create two small public modules: `data.ordering` exporting
  `enum class Ordering { Ordered, Unordered }` plus `ordering_name`, and
  `data.time_mode` exporting `enum class TimeMode { Local, Zoned }` plus
  `time_mode_name`. Duration's `DurationUnitGroup` and `DurationResolution` enums stay
  inside `data.duration_type` because only Duration uses them.
- **Rationale**: Ordering is consumed by both Set and Map; TimeMode by both Time and
  DateTime. A shared public module avoids duplicate enums and mirrors the precedent of
  `data.storage` (shared by String and List). They are part of the public interface, so
  the internal `data.detail` partition is the wrong home.
- **Alternatives considered**: duplicating the enum per type (incompatible constants for
  the same concept); nesting them in one of the consuming modules (creates an arbitrary
  dependency direction); placing them in `data.detail` (they are public API).

## D5. Duration resolution ordering

- **Decision**: Declare `DurationResolution` enumerators from coarsest to finest (Year,
  Month, Day, Hour, Minute, Second, Millisecond, Microsecond, Nanosecond) and implement
  "equal to or finer than" as an underlying-value comparison
  (`provided >= required`). Group validity is a small per-group allowed-range check:
  year-to-month accepts Year..Month; day-to-second accepts Day..Nanosecond.
- **Rationale**: The spec fixes the coarse-to-fine order, so encoding it in the
  enumerator order makes the compatibility rule one integral comparison and keeps the
  validation table trivially auditable.
- **Alternatives considered**: a lookup table of pairwise comparisons (more code, same
  result); separate per-group resolution enums (would break the single mandated
  `%1`-substituted diagnostic texts and complicate the shared compatibility rule).

## D6. Mandated diagnostics with `%1`/`%2` placeholders

- **Decision**: Keep the exact mandated texts as `constexpr std::string_view` constants
  in the internal `data.detail:diagnostics` partition and add a small substitution
  helper that replaces `%1` (and `%2` when present) with rendered argument text before
  `throw_invalid_definition` is called.
- **Rationale**: Phase 1 already centralizes mandated texts in this partition; the new
  Decimal, Duration, Set, and Map diagnostics differ only by carrying placeholders.
  One helper keeps every message byte-exact and testable.
- **Alternatives considered**: `std::format` (placeholder syntax `{}` differs from the
  mandated `%1` style, so the stored constant would no longer be the mandated text);
  ad-hoc string concatenation at each throw site (duplicates formatting and risks
  drift from the mandated text).

## D7. Category expansion and the Map value-type constraint

- **Decision**: Update the `kMembers` arrays: Numeric = {Integer, Float, Decimal},
  Collection = {List, Set, Map}, Sequenceable = {List, Sequence, Set, Map}. The
  categories' optional element constraint keeps comparing against `element_type()` for
  List, Sequence, and Set, and compares against `value_type()` for Map. The category
  check dispatches on the provided member's `TypeId` to pick the constrained type; a
  member without the applicable type stays incompatible with a constrained category.
- **Rationale**: The existing `check_element_constraint` helper already implements the
  "present and recursively compatible" rule for element-bearing types; Map only changes
  which nested type participates. Dispatching in the category keeps `MapType` free of
  category knowledge.
- **Alternatives considered**: giving `MapType` an `element_type()` alias returning the
  value type (misleading public API); a virtual `category_constrained_type()` on
  `DataType` (spreads category policy across all data types for one special case).

## D8. Predefined/prebuilt type accessors

- **Decision**: Follow the Phase 1 pattern: each predefined form is an exported accessor
  function in its concrete type module returning a function-local
  `static const std::shared_ptr<const Type>` built by the module's factory. New
  accessors: `boolean()`; `decimal()`; `date()`; `time_type()`, `local_time()`,
  `zoned_time()`; `date_time()`, `local_date_time()`, `zoned_date_time()`;
  `duration()`, `year_to_month_duration()`, `day_to_second_duration()`; `set()`,
  `ordered_set()`, `unordered_set()`; `map()`, `ordered_map()`, `unordered_map()`.
  (`time_type()` avoids shadowing issues with the C library `time` function brought in
  via standard headers; all other names are unambiguous.)
- **Rationale**: Function-local statics give thread-safe one-time construction and lazy
  cost, identical to the 20 existing accessors; consumers get each predefined form
  without recreating its properties (FR-022).
- **Alternatives considered**: global inline variables in module scope (eager
  construction order concerns across modules); a central registry module (Phase 1
  explicitly rejected a separate aggregation module).

## D9. Decimal property representation

- **Decision**: `DecimalType` stores `std::optional<unsigned int>` precision and scale.
  The constructor normalizes "precision without scale" to scale 0, rejects the four
  invalid definitions with their mandated texts, and computes
  `std::optional<unsigned int> integer_digits = precision - scale` once when both are
  defined. Unsignedness is enforced by the parameter type ("unsigned by design").
- **Rationale**: Matches the spec's non-negative whole-number domain and the
  "calculated once during construction" instruction; `unsigned int` comfortably holds
  the 1..65 range while keeping the API free of invalid negative inputs.
- **Alternatives considered**: signed `int` with runtime negativity checks (weaker than
  enforcing by design); `std::uint8_t` (awkward stream/format promotion, no benefit).

## D10. Build and test integration

- **Decision**: Extend the existing `data_library` target's `CXX_MODULES` file set and
  private sources, and the existing `data_library_tests` executable, in place. No new
  CMake targets, options, or dependencies; GoogleTest stays pinned at v1.15.2.
- **Rationale**: One library and one test binary keep the build graph simple and the
  workflow reproducible; CMake 3.28 module scanning already orders the new units.
- **Alternatives considered**: a separate `phase2` library or test binary (splits one
  cohesive type system and complicates imports for no gain).
