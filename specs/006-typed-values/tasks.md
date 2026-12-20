---
description: "Task list for Phase 5 typed values"
---

# Tasks: Phase 5 Typed Values

**Input**: Design documents from `/specs/006-typed-values/`

**Prerequisites**: plan.md (required), spec.md (required for user stories), research.md, data-model.md, contracts/typed-value-api.md, quickstart.md

**Tests**: Required by the specification's validation scenarios and measurable outcomes. Add focused GoogleTest coverage in the existing `data_library_tests` target and run CTest for regression validation.

**Organization**: Tasks are grouped by user story so each story can be implemented and validated independently.

## Format: `- [ ] [TaskID] [P?] [Story?] Description with file path`

- **[P]**: Can run in parallel with other `[P]` tasks in the same phase because it uses different files
- **[Story]**: Maps the task to a user story from spec.md
- Every task includes an exact repository file path

## Path Conventions

- Library source: `src/`
- Unit tests: `tests/unit/`
- Feature design: `specs/006-typed-values/`

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Register the planned Phase 5 source, module, and test units with the existing CMake targets.

- [X] T001 Register `types/data_type_for.cppm` and the new `values/value.cppm` and `values/value.cpp` module units in `src/CMakeLists.txt`
- [X] T002 Register `unit/data_type_for_tests.cpp` and `unit/value_tests.cpp` with the `data_library_tests` target in `tests/CMakeLists.txt`

**Checkpoint**: The existing static library and GoogleTest target know every planned Phase 5 file.

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Add the exact type-directed, zero-initialized accessor construction and stable identifiers required by every `Value` construction path.

**CRITICAL**: No user story work can begin until this phase is complete.

- [X] T003 [P] Add `Int::kAccessorId`, the `std::shared_ptr<const IntegerType>` constructor, and ASD-STE100 and Zinsser-compliant Doxygen comments in `src/accessors/primitive_types/int.cppm`
- [X] T004 [P] Add `UInt::kAccessorId`, the `std::shared_ptr<const IntegerType>` constructor, and ASD-STE100 and Zinsser-compliant Doxygen comments in `src/accessors/primitive_types/uint.cppm`
- [X] T005 [P] Add `Float::kAccessorId`, the `std::shared_ptr<const FloatType>` constructor, and ASD-STE100 and Zinsser-compliant Doxygen comments in `src/accessors/primitive_types/float.cppm`
- [X] T006 Implement `Int` type-directed construction with exact type retention, embedded signed zero, validation order `Integer type must be access level.` then `Integer type must be signed.`, and Access-level enforcement in `src/accessors/primitive_types/int.cpp`
- [X] T007 Implement `UInt` type-directed construction with exact type retention, embedded unsigned zero, validation order `Integer type must be access level.` then `Integer type must be unsigned.`, and Access-level enforcement in `src/accessors/primitive_types/uint.cpp`
- [X] T008 Implement `Float` type-directed construction with exact type retention, embedded floating zero, Access-level enforcement, and diagnostic `Float type must be access level.` in `src/accessors/primitive_types/float.cpp`

**Checkpoint**: `Int`, `UInt`, and `Float` each construct an embedded zero value from an exact Access-level type, and expose their stable `AccessorId`.

---

## Phase 3: User Story 1 - Create a typed value from a C++ value (Priority: P1) MVP

**Goal**: Construct `Value` directly from each supported fixed-width C++ numeric value while preserving the exact predefined type and concrete accessor kind.

**Independent Test**: Run focused mapping and `value` CTest expressions, construct values from all ten exact C++ types, inspect each type and accessor, and verify supplied values, width boundaries, range rejection, and non-finite rejection.

### Tests for User Story 1

- [X] T009 [P] [US1] Add compile-time and runtime tests for all ten exact `supported_cpp_value`/`data_type_for<T>()` mappings and unsupported-type rejection in `tests/unit/data_type_for_tests.cpp`
- [X] T010 [P] [US1] Add direct `Value` construction tests for signed, unsigned, and floating types, exact narrow widths, boundary values, range failures, non-finite failures, and non-publication on failure in `tests/unit/value_tests.cpp`

### Implementation for User Story 1

- [X] T011 [US1] Create `supported_cpp_value` and constrained `data_type_for<T>()` with exact mappings for `std::int8_t`, `std::int16_t`, `std::int32_t`, `std::int64_t`, `std::uint8_t`, `std::uint16_t`, `std::uint32_t`, `std::uint64_t`, `std::float32_t`, and `std::float64_t` in `src/types/data_type_for.cppm`
- [X] T012 [US1] Create the `data.value` module interface with `Value` ownership of one non-null `std::unique_ptr<Accessor>`, complete constrained constructor declarations, and ASD-STE100 and Zinsser-compliant Doxygen comments in `src/values/value.cppm`
- [X] T013 [US1] Implement the constrained direct C++ value constructor by resolving `data_type_for<T>()`, creating the exact zero-initialized accessor, applying the concrete `set` validation, and publishing ownership only after success in `src/values/value.cppm`

**Checkpoint**: Every supported C++ numeric value creates a usable `Value` with its exact mapped type and concrete kind, while invalid numeric input produces no wrapper.

---

## Phase 4: User Story 2 - Create an initialized value from a data type (Priority: P1)

**Goal**: Construct `Value` from a known Access-level numeric data type and obtain an exact-type, zero-initialized, embedded accessor.

**Independent Test**: Construct all three concrete accessor kinds and `Value` objects from every supported predefined numeric type, verify exact identity and zero value, and reject null, Compare-level, missing-identifier, wrong-signedness, and unsupported-identifier inputs with exact diagnostics.

### Tests for User Story 2

- [X] T014 [P] [US2] Add `Int` type-only construction tests for signed zero, exact type retention, null/Compare-level rejection, and unsigned rejection in `tests/unit/int_accessor_tests.cpp`
- [X] T015 [P] [US2] Add `UInt` type-only construction tests for unsigned zero, exact type retention, null/Compare-level rejection, and signed rejection in `tests/unit/uint_accessor_tests.cpp`
- [X] T016 [P] [US2] Add `Float` type-only construction tests for floating zero, exact type retention, and null/Compare-level rejection in `tests/unit/float_accessor_tests.cpp`
- [X] T017 [P] [US2] Add `Value` data-type construction tests for all supported numeric types, invalid levels, missing identifiers, and exact unsupported-kind diagnostic `Value does not support the {accessor-name} accessor.` in `tests/unit/value_tests.cpp`

### Implementation for User Story 2

- [X] T018 [US2] Implement data-type validation and identifier dispatch that reject null, non-Access, missing identifier, and unsupported kinds, preserve the exact supplied type, and publish only a non-null supported accessor in `src/values/value.cpp`

**Checkpoint**: Data-type-only construction creates exact zero-initialized numeric values and all invalid type paths fail before ownership publication.

---

## Phase 5: User Story 4 - Copy, move, and assign values safely (Priority: P1)

**Goal**: Duplicate and transfer `Value` objects without changing concrete kind, destination type, or storage mode, while rejecting unlike-kind assignment before any accessor or provider read.

**Independent Test**: Copy and move embedded, provider-backed, and read-only values of all kinds; assign matching kinds across widths and unlike kinds; verify exact diagnostics, destination retention, read-only ordering, provider call counts, range rollback, and exception propagation.

### Tests for User Story 4

- [X] T019 [US4] Add copy/move/assignment tests for all three kinds, mutable snapshots, provider ownership, read-only state, same-kind destination retention, unlike-kind no-read behavior, exact assignment diagnostic, rollback, and provider failure identity in `tests/unit/value_tests.cpp`

### Implementation for User Story 4

- [X] T020 [US4] Implement `Value` copy construction by identifier-selected concrete copying and move construction by unique-pointer transfer without a provider read, and reject unsupported accessor identifiers before concrete copying in `src/values/value.cpp`
- [X] T021 [US4] Implement copy assignment by comparing identifiers before access, rejecting unlike kinds with `Value of data type {source-description} cannot be assigned to a value of data type {destination-description}.`, and delegating matching kinds to concrete assignment in `src/values/value.cpp`

**Checkpoint**: Copy, move, and matching assignment preserve concrete behavior; unlike assignment leaves both values untouched and performs no provider read.

---

## Phase 6: User Story 3 - Transfer a concrete accessor into a value (Priority: P2)

**Goal**: Move an initialized supported accessor, including provider-backed and read-only state, into a single-owner `Value` without copying or reading it.

**Independent Test**: Move embedded and provider-backed `Int`, `UInt`, and `Float` accessors into values, verify exact type and state, and confirm provider ownership and read-only behavior remain intact.

### Tests for User Story 3

- [X] T022 [US3] Add constrained accessor-move tests for all three concrete kinds, embedded state, provider state, read-only state, zero provider reads during move, and unsupported-accessor compile-time rejection in `tests/unit/value_tests.cpp`

### Implementation for User Story 3

- [X] T023 [US3] Implement the `supported_value_accessor` concept and exact concrete-accessor forwarding move constructor using exclusive `unique_ptr` ownership and cv/reference normalization in `src/values/value.cppm`

**Checkpoint**: Any supported initialized accessor transfers all state and provider ownership into `Value` without a copy or provider operation.

---

## Phase 7: User Story 5 - Inspect and use a value's concrete accessor (Priority: P2)

**Goal**: Expose the contained data type and safely narrow `Value` to mutable or immutable `Int`, `UInt`, or `Float` access.

**Independent Test**: Request the data type and matching accessor from every supported kind, use mutable and immutable overloads, and confirm each unlike-kind request throws the exact diagnostic before downcasting.

### Tests for User Story 5

- [X] T024 [US5] Add `data_type()` and mutable/const `as<T>()` tests for all matching kinds, exact reference identity, all unlike kinds, exact `Value is a {contained-name}, not a {requested-name}.` diagnostics, and unsupported narrowing constraints in `tests/unit/value_tests.cpp`

### Implementation for User Story 5

- [X] T025 [US5] Implement identifier-checked mutable and const `as<T>()` template overloads that return `T&` or `const T&`, never copy or transfer ownership, and do not downcast before a mismatch check in `src/values/value.cppm`
- [X] T026 [US5] Implement `data_type()` by returning the exact data type exposed by the non-null contained accessor in `src/values/value.cpp`

**Checkpoint**: Consumers receive safe concrete access while immutable values remain immutable and mismatches cannot fall through to an unsafe cast.

---

## Phase 8: Polish & Cross-Cutting Concerns

**Purpose**: Verify the complete public contract, retained behavior, and repeatable delivery checks across all stories.

- [X] T027 Add compile-time availability assertions for deleted default construction and move assignment, supported copy/move/copy-assignment operations, constrained constructors, and constrained narrowing in `tests/unit/value_tests.cpp`
- [X] T028 Validate exact public declarations and Doxygen text against `specs/006-typed-values/contracts/typed-value-api.md`, then correct any drift in `src/values/value.cppm`
- [X] T029 [P] Run focused mapping validation and correct any failures in `tests/unit/data_type_for_tests.cpp` following `specs/006-typed-values/quickstart.md`
- [X] T030 [P] Run focused accessor and value validation and correct any failures in `tests/unit/value_tests.cpp`, `tests/unit/int_accessor_tests.cpp`, `tests/unit/uint_accessor_tests.cpp`, and `tests/unit/float_accessor_tests.cpp` following `specs/006-typed-values/quickstart.md`
- [X] T031 Run the full `data_library_tests` CTest suite and verify all existing type, compatibility, accessor, provider, comparison, and read-only checks pass as documented in `specs/006-typed-values/quickstart.md`

**Checkpoint**: All compile-time contracts, focused scenarios, exact diagnostics, provider semantics, and regression checks pass.

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies; start immediately
- **Foundational (Phase 2)**: Depends on Setup and blocks all user stories
- **User Story 1 (Phase 3, P1)**: Depends on Foundational and provides the initial MVP
- **User Story 2 (Phase 4, P1)**: Depends on Foundational and can proceed after or in parallel with US1
- **User Story 4 (Phase 5, P1)**: Depends on Foundational and direct or type-directed `Value` construction from Phases 3-4
- **User Story 3 (Phase 6, P2)**: Depends on Foundational and the public `Value` representation
- **User Story 5 (Phase 7, P2)**: Depends on a constructible `Value` from Phases 3-4
- **Polish (Phase 8)**: Depends on all stories selected for delivery

### User Story Completion Order

```text
Setup
  -> Foundational
       -> US1 (MVP)
       -> US2
            -> US4
       -> US3
       -> US5
            -> Polish
```

US1, US2, US3, and US5 can be staffed in parallel after the Foundation. US4 can begin as soon as constructible values exist and is safest after US1 or US2 provides its test fixtures.

### Within Each User Story

- Write and observe failing focused tests before its implementation tasks
- Implement contracts and models before higher-level dispatch
- Preserve concrete accessor validation, provider operations, and read-only behavior
- Complete the story checkpoint before claiming that story complete

---

## Parallel Opportunities

### Setup and Foundation

- T003, T004, and T005 can proceed in parallel because each changes a different accessor interface.

### User Story 1

- Run T009 and T010 together after task setup because they target separate test files.

### User Story 2

- Run T014, T015, T016, and T017 together because each targets a separate test file.

### P1 Story Parallelism

- After Phase 2, US1 and US2 can proceed in parallel.
- US4 can start once either US1 or US2 supplies the `Value` construction fixtures needed by its tests.

### P2 Story Parallelism

- US3 and US5 can proceed independently once the `Value` interface and a construction path exist.
- T029 and T030 can run in parallel because they use different focused CTest filters.

---

## Parallel Example: User Story 2

```text
Task: T014 Add Int type-only tests in tests/unit/int_accessor_tests.cpp
Task: T015 Add UInt type-only tests in tests/unit/uint_accessor_tests.cpp
Task: T016 Add Float type-only tests in tests/unit/float_accessor_tests.cpp
Task: T017 Add Value data-type tests in tests/unit/value_tests.cpp
```

---

## Implementation Strategy

### MVP First (User Story 1 Only)

1. Complete Phase 1: Setup
2. Complete Phase 2: Foundational accessor construction
3. Complete Phase 3: User Story 1
4. **STOP and VALIDATE**: Run the mapping and direct-value scenarios independently
5. Demo direct typed values before adding other construction paths

### Incremental Delivery

1. Setup + Foundation -> exact zero-initialized numeric accessors
2. Add US1 -> direct C++ typed values (MVP)
3. Add US2 -> data-type-directed zero values
4. Add US4 -> copy, move, and assignment workflows
5. Add US3 -> existing accessor ownership transfer
6. Add US5 -> safe concrete narrowing
7. Run Phase 8 focused and full regression validation

### Parallel Team Strategy

With multiple developers:

1. Complete Setup and the three accessor interfaces together
2. Split accessor implementations by numeric kind
3. After Foundation:
   - Developer A: US1
   - Developer B: US2
   - Developer C: US3 and US5 after the `Value` interface exists
   - Developer D: US4 after a construction path exists
4. Merge on the shared `src/values/value.cpp` file sequentially or through coordinated small changes

---

## Notes

- Every usable `Value` must own exactly one non-null supported accessor.
- Direct C++ construction must retain the exact mapped type; it must not widen to the existing 64-bit constructors.
- Copy assignment must retain destination type and storage mode.
- Read-only rejection must occur before reading a source provider.
- Provider exceptions must propagate unchanged with no retry or translation.
- A moved-from `Value` or accessor has no supported inspection or update behavior.
- Tests must verify the exact diagnostics specified by the API contract.
