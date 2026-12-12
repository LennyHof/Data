---

description: "Task list for Phase 4 Primitive Value Accessors"
---

# Tasks: Phase 4 Primitive Value Accessors

**Input**: Design documents from `/specs/005-primitive-accessors/`

**Prerequisites**: plan.md (required), spec.md (required), research.md, data-model.md, contracts/primitive-accessor-api.md, quickstart.md

**Tests**: GoogleTest coverage is required by the feature specification, implementation plan, and constitution; focused story tests are included before implementation.

**Organization**: Tasks are grouped by user story so each story can be implemented and tested independently after the foundational phase.

## Format: `[ID] [P?] [Story?] Description with file path`

- **[P]**: Can run in parallel with other tasks at the same dependency level
- **[Story]**: User story label for story-phase tasks (`US1`, `US2`, `US3`, or `US4`)
- Every task identifies the exact source, test, or design file involved

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Register the new module and test files in the existing C++23 build

- [X] T001 Create the planned accessor and adaptor module directories under `src/accessors/` and `src/adaptors/`
- [X] T002 Add all planned accessor and adaptor `.cppm` module interface and `.cpp` implementation files to `src/CMakeLists.txt`
- [X] T003 Add `tests/unit/accessor_contract_tests.cpp`, `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` to `tests/CMakeLists.txt`

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Establish the common state contract and provider contracts required by all concrete accessors

**CRITICAL**: No user story implementation begins until this phase is complete.

- [X] T004 [P] Declare the abstract `Accessor` base with `data_type()`, irreversible read-only state, protected constructors, virtual destructor, and `ensure_mutable()` in `src/accessors/accessor.cppm`
- [X] T005 Implement mutable and read-only-aware `Accessor` construction, permanent `set_read_only()`, `is_read_only()`, and the exact `Unable to update a read-only value.` validation in `src/accessors/accessor.cpp`
- [X] T006 [P] Declare the provider `IntAdaptor` pure virtual `set(const IntegerType&, std::int64_t)` and `get(const IntegerType&) const` contract in `src/adaptors/primitive_types/int_adaptor.cppm`
- [X] T007 [P] Declare the provider `UIntAdaptor` pure virtual `set(const IntegerType&, std::uint64_t)` and `get(const IntegerType&) const` contract in `src/adaptors/primitive_types/uint_adaptor.cppm`
- [X] T008 [P] Declare the provider `FloatAdaptor` pure virtual `set(const FloatType&, double)` and `get(const FloatType&) const` contract in `src/adaptors/primitive_types/float_adaptor.cppm`
- [X] T009 Verify all foundational module interfaces compile as named C++23 modules without `import std` through `src/CMakeLists.txt`

**Checkpoint**: Common accessor state and provider interfaces are available to every story.

---

## Phase 3: User Story 1 - Work with numeric values through a consistent interface (Priority: P1) MVP

**Goal**: Provide embedded signed integer, unsigned integer, and floating-point values with validation, read-only behavior, and comparisons.

**Independent Test**: Construct each direct value accessor, read and update valid values, verify boundaries and exact diagnostics, compare represented values, make it read-only, and verify all subsequent updates fail.

### Tests for User Story 1

- [X] T010 [P] [US1] Add embedded `Int` tests for `int64()` association, valid get/set, signed storage boundaries, exact range diagnostics, unchanged values after rejection, strong-order comparisons, and read-only rejection in `tests/unit/int_accessor_tests.cpp`
- [X] T011 [P] [US1] Add embedded `UInt` tests for `uint64()` association, valid get/set, unsigned storage boundaries, exact range diagnostics, unchanged values after rejection, strong-order comparisons, and read-only rejection in `tests/unit/uint_accessor_tests.cpp`
- [X] T012 [P] [US1] Add embedded `Float` tests for `float64()` association, valid get/set, finite boundaries, NaN/infinity rejection, exact range diagnostics, unchanged values after rejection, partial-order comparisons, and read-only rejection in `tests/unit/float_accessor_tests.cpp`
- [X] T013 [P] [US1] Add common contract tests for default construction prohibition, `data_type()`, permanent idempotent read-only transitions, and the exact update diagnostic in `tests/unit/accessor_contract_tests.cpp`

### Implementation for User Story 1

- [X] T014 [P] [US1] Declare the non-default-constructible `Int` API, 64-bit embedded value state, associated `IntegerType`, get/set, and comparison contract in `src/accessors/primitive_types/int.cppm`
- [X] T015 [P] [US1] Declare the non-default-constructible `UInt` API, 64-bit embedded value state, associated `IntegerType`, get/set, and comparison contract in `src/accessors/primitive_types/uint.cppm`
- [X] T016 [P] [US1] Declare the non-default-constructible `Float` API, 64-bit embedded value state, associated `FloatType`, get/set, and comparison contract in `src/accessors/primitive_types/float.cppm`
- [X] T017 [P] [US1] Implement `Int` direct construction, embedded get/set, type-specific signed range validation, read-only-first update ordering, and strong value comparisons in `src/accessors/primitive_types/int.cpp`
- [X] T018 [P] [US1] Implement `UInt` direct construction, embedded get/set, type-specific unsigned range validation, read-only-first update ordering, and strong value comparisons in `src/accessors/primitive_types/uint.cpp`
- [X] T019 [P] [US1] Implement `Float` direct construction, embedded get/set, finite range and NaN/infinity validation, read-only-first update ordering, and partial value comparisons in `src/accessors/primitive_types/float.cpp`
- [X] T020 [US1] Run focused embedded and common accessor tests listed in `specs/005-primitive-accessors/quickstart.md` and correct failures in the `src/accessors/` and `tests/unit/` files

**Checkpoint**: Embedded numeric accessors are complete and independently testable.

---

## Phase 4: User Story 2 - Preserve provider-backed values behind adaptors (Priority: P1)

**Goal**: Delegate numeric reads and updates to exclusively owned, type-specific provider adaptors.

**Independent Test**: Use mock adaptors for each numeric kind and verify exact type/value arguments, one call per operation, constructor diagnostics, pre-delegation rejection, and unchanged provider exception propagation.

### Tests for User Story 2

- [X] T021 [P] [US2] Add `Int` mock-adaptor tests for constructor validation order, signedness, null adaptor rejection, exact type forwarding, one-call read/update behavior, zero calls after local rejection, and unchanged provider failures in `tests/unit/int_accessor_tests.cpp`
- [X] T022 [P] [US2] Add `UInt` mock-adaptor tests for constructor validation order, signedness, null adaptor rejection, exact type forwarding, one-call read/update behavior, zero calls after local rejection, and unchanged provider failures in `tests/unit/uint_accessor_tests.cpp`
- [X] T023 [P] [US2] Add `Float` mock-adaptor tests for constructor validation order, access-level type and null adaptor rejection, exact type forwarding, one-call read/update behavior, zero calls after local rejection, and unchanged provider failures in `tests/unit/float_accessor_tests.cpp`

### Implementation for User Story 2

- [X] T024 [P] [US2] Implement the provider-backed `Int` constructor and variant dispatch, validating non-null type then access level, signedness, and non-null adaptor before moving exclusive ownership and delegating without catching in `src/accessors/primitive_types/int.cpp`
- [X] T025 [P] [US2] Implement the provider-backed `UInt` constructor and variant dispatch, validating non-null type then access level, unsignedness, and non-null adaptor before moving exclusive ownership and delegating without catching in `src/accessors/primitive_types/uint.cpp`
- [X] T026 [P] [US2] Implement the provider-backed `Float` constructor and variant dispatch, validating non-null type then access level and non-null adaptor before moving exclusive ownership and delegating without catching in `src/accessors/primitive_types/float.cpp`
- [X] T027 [US2] Run focused provider-backed scenarios from `specs/005-primitive-accessors/quickstart.md` and correct call-count, validation-order, and propagation failures in `src/accessors/` and `tests/unit/`

**Checkpoint**: Provider-backed access works independently for all three numeric kinds.

---

## Phase 5: User Story 3 - Safely copy, move, and assign numeric accessors (Priority: P2)

**Goal**: Provide detached snapshots on copy, ownership transfer on move, and destination-preserving copy assignment.

**Independent Test**: Exercise embedded and provider-backed copy construction, move construction, and copy assignment, including read-only state, self-assignment, provider failures, and compile-time deletion of move assignment.

### Tests for User Story 3

- [X] T028 [P] [US3] Add `Int` ownership tests for one-read copy snapshots, mutable copied state, move construction, provider ownership transfer, embedded/provider destination-retaining assignment, self-assignment, read-only rejection, and deleted move assignment in `tests/unit/int_accessor_tests.cpp`
- [X] T029 [P] [US3] Add `UInt` ownership tests for one-read copy snapshots, mutable copied state, move construction, provider ownership transfer, embedded/provider destination-retaining assignment, self-assignment, read-only rejection, and deleted move assignment in `tests/unit/uint_accessor_tests.cpp`
- [X] T030 [P] [US3] Add `Float` ownership tests for one-read copy snapshots, mutable copied state, move construction, provider ownership transfer, embedded/provider destination-retaining assignment, self-assignment, read-only rejection, and deleted move assignment in `tests/unit/float_accessor_tests.cpp`
- [X] T031 [P] [US3] Add shared static assertions and common read-only copy/move checks in `tests/unit/accessor_contract_tests.cpp`

### Implementation for User Story 3

- [X] T032 [P] [US3] Implement `Int` copy construction, move construction, copy assignment, self-assignment behavior, and deleted move assignment while preserving destination type and active storage mode in `src/accessors/primitive_types/int.cpp`
- [X] T033 [P] [US3] Implement `UInt` copy construction, move construction, copy assignment, self-assignment behavior, and deleted move assignment while preserving destination type and active storage mode in `src/accessors/primitive_types/uint.cpp`
- [X] T034 [P] [US3] Implement `Float` copy construction, move construction, copy assignment, self-assignment behavior, and deleted move assignment while preserving destination type and active storage mode in `src/accessors/primitive_types/float.cpp`
- [X] T035 [US3] Run ownership, read-only, and compile-time scenarios from `specs/005-primitive-accessors/quickstart.md` and correct semantic or declaration failures in `src/accessors/` and `tests/unit/`

**Checkpoint**: Copy, move, and assignment behavior is stable and independently testable.

---

## Phase 6: User Story 4 - Select the correct accessor from a type (Priority: P2)

**Goal**: Refine accessor identifiers for signedness and time-zone mode without changing unrelated type behavior.

**Independent Test**: Query every integer, time, and date-time access-level variant and confirm the required identifier and display name, while compare-level and unrelated mappings remain unchanged.

### Tests for User Story 4

- [X] T036 [P] [US4] Extend identifier tests for the complete enum order `Boolean, Int, UInt, Float, Decimal, ByteString, Utf8String, Date, Time, ZonedTime, DateTime, ZonedDateTime, YearToMonthDuration, DayToSecondDuration, List, Set, Map, Sequence`, display names, refined access-level mappings, compare-level absence, and preserved mappings in `tests/unit/accessor_id_tests.cpp`

### Implementation for User Story 4

- [X] T037 [US4] Rename `AccessorId::Integer` to `AccessorId::Int` and insert `UInt`, `ZonedTime`, and `ZonedDateTime` in the required order in `src/types/accessor_id.cppm`
- [X] T038 [P] [US4] Update the complete identifier-to-display-name mapping for every added and renamed member in `src/types/accessor_id.cpp`
- [X] T039 [P] [US4] Select `Int` or `UInt` by `IntegerEncoding` for access-level integer types while preserving compare-level absence in `src/types/primitive_types/integer_type.cpp`
- [X] T040 [P] [US4] Select `Time` or `ZonedTime` by `TimeMode` for access-level time types while preserving compare-level absence in `src/types/primitive_types/time_type.cpp`
- [X] T041 [P] [US4] Select `DateTime` or `ZonedDateTime` by `TimeMode` for access-level date-time types while preserving compare-level absence in `src/types/primitive_types/date_time_type.cpp`
- [X] T042 [US4] Run refined identifier and existing regression scenarios from `specs/005-primitive-accessors/quickstart.md` and correct regressions in `src/types/` and `tests/unit/accessor_id_tests.cpp`

**Checkpoint**: Refined accessor identifiers are correct and existing identifier behavior is preserved.

---

## Phase 7: Polish & Cross-Cutting Concerns

**Purpose**: Confirm integrated quality, API consistency, and full regression compatibility

- [X] T043 [P] Review all public comments in `src/accessors/accessor.cppm`, `src/accessors/primitive_types/*.cppm`, `src/adaptors/primitive_types/*.cppm`, and all new .cppm and .cpp files for consistent Doxygen form, intent-focused wording, and no specification identifiers
- [X] T044 [P] Verify `src/CMakeLists.txt` exposes every planned module through the `data_library` target and includes every implementation unit
- [X] T045 [P] Verify `tests/CMakeLists.txt` registers every Phase 4 test file in `data_library_tests` without removing existing tests
- [X] T046 Run all configure, build, focused CTest, and full CTest commands documented in `specs/005-primitive-accessors/quickstart.md` from the repository root and resolve all failures in affected files under `src/` and `tests/`
- [X] T047 Review the implemented API and diagnostics against `specs/005-primitive-accessors/contracts/primitive-accessor-api.md` and correct any mismatch in `src/accessors/` or `src/adaptors/`

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies; starts immediately.
- **Foundational (Phase 2)**: Depends on Setup and blocks all user stories.
- **User Story 1 (Phase 3)**: Depends on Foundational completion.
- **User Story 2 (Phase 4)**: Depends on Foundational and the concrete accessor interfaces established by User Story 1.
- **User Story 3 (Phase 5)**: Depends on User Stories 1 and 2 because assignment must preserve both embedded and provider-backed modes.
- **User Story 4 (Phase 6)**: Depends on Foundational for build availability but has no behavioral dependency on numeric storage stories.
- **Polish (Phase 7)**: Depends on all desired user stories.

### User Story Completion Order

```text
Foundational
    ├── US1 (embedded numeric values) ── US2 (provider-backed values) ── US3 (ownership)
    └── US4 (refined identifiers)

Recommended delivery: US1 → US2 → US3, with US4 parallel to US1-US3 when capacity permits.
```

### Within Each User Story

1. Add story tests first and confirm they fail for the missing behavior.
2. Implement public declarations required by the story.
3. Implement the concrete behavior and exact validation.
4. Run the story's focused CTest expression.
5. Complete the story checkpoint before claiming independent delivery.

### Parallel Opportunities

- Foundational adaptor contracts T006-T008 can run in parallel after the `Accessor` interface exists.
- US1 test files T010-T013 can run in parallel, followed by the three interface tasks T014-T016 and three implementation tasks T017-T019 in parallel by numeric kind.
- US2 test files T021-T023 and provider implementations T024-T026 can proceed in parallel by numeric kind.
- US3 test files T028-T031 and ownership implementations T032-T034 can proceed in parallel by numeric kind.
- US4 display and type-mapping tasks T038-T041 can run in parallel after enum task T037.
- Polish reviews T043-T045 can run in parallel before final full validation.

---

## Parallel Example: User Story 1

```text
Interface work after tests:
  T014 [US1] src/accessors/primitive_types/int.cppm
  T015 [US1] src/accessors/primitive_types/uint.cppm
  T016 [US1] src/accessors/primitive_types/float.cppm

Implementation work after corresponding interfaces:
  T017 [US1] src/accessors/primitive_types/int.cpp
  T018 [US1] src/accessors/primitive_types/uint.cpp
  T019 [US1] src/accessors/primitive_types/float.cpp
```

## Parallel Example: User Story 2

```text
Test work by adaptor kind:
  T021 [US2] tests/unit/int_accessor_tests.cpp
  T022 [US2] tests/unit/uint_accessor_tests.cpp
  T023 [US2] tests/unit/float_accessor_tests.cpp

Provider implementation by kind:
  T024 [US2] src/accessors/primitive_types/int.cpp
  T025 [US2] src/accessors/primitive_types/uint.cpp
  T026 [US2] src/accessors/primitive_types/float.cpp
```

## Parallel Example: User Story 3

```text
Ownership implementation by kind:
  T032 [US3] src/accessors/primitive_types/int.cpp
  T033 [US3] src/accessors/primitive_types/uint.cpp
  T034 [US3] src/accessors/primitive_types/float.cpp
```

## Parallel Example: User Story 4

```text
After T037:
  T038 [US4] src/types/accessor_id.cpp
  T039 [US4] src/types/primitive_types/integer_type.cpp
  T040 [US4] src/types/primitive_types/time_type.cpp
  T041 [US4] src/types/primitive_types/date_time_type.cpp
```

---

## Implementation Strategy

### MVP First (User Story 1)

1. Complete Phase 1 and Phase 2.
2. Complete User Story 1 embedded numeric access and read-only behavior.
3. Stop and validate all User Story 1 focused tests.
4. Demo a direct `Int`, `UInt`, and `Float` independently before adding provider behavior.

### Incremental Delivery

1. Add provider-backed behavior in User Story 2 and validate delegation and failures.
2. Add ownership and assignment behavior in User Story 3 and validate all storage transitions.
3. Add refined identifiers in User Story 4 in parallel or after the numeric accessor stories.
4. Complete integrated regression and contract validation in the Polish phase.

### Parallel Team Strategy

- Team A: common accessor and `Int`.
- Team B: `UInt`.
- Team C: `Float`.
- Team D: refined accessor identifiers.

Each team owns its corresponding source and test paths, while coordinating shared CMake registration and final integration tasks.

---

## Phase 8: Convergence

- [X] T048 CRITICAL Add complete numeric boundary, non-finite, exact-diagnostic, unchanged-value, and zero-provider-delegation assertions for every supported storage width in `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, `tests/unit/float_accessor_tests.cpp`, and `tests/unit/accessor_contract_tests.cpp` per Constitution III, SC-003, and SC-004 (partial)
- [X] T049 Add provider update-failure propagation assertions for `Int`, `UInt`, and `Float` without assuming provider rollback in `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` per SC-012 and T021-T023 (partial)
- [X] T050 Add equality, inequality, less-than, less-than-or-equal, greater-than, and greater-than-or-equal checks across lower, equal, and higher values for every concrete numeric accessor in `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` per US1/AC4 and SC-007 (partial)
- [X] T051 Complete embedded and provider-backed copy, move, self-assignment, destination-retaining assignment, and read-only-state assertions for all three numeric accessors in `tests/unit/accessor_contract_tests.cpp`, `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` per US3/AC1-AC7, SC-005, and SC-006 (partial)
- [X] T052 Assert every exact constructor diagnostic and validation precedence for null types, compare-level types, signedness mismatches, and null adaptors in `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` per SC-010 and SC-011 (partial)
