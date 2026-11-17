---
description: "Implementation task list for Phase 2 Type Usability and Expansion"
---

# Tasks: Phase 2 Type Usability and Expansion

**Input**: Design documents from `specs/003-phase2-type-enhancements/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md), [data-model.md](./data-model.md), [contracts/](./contracts/), [quickstart.md](./quickstart.md)

**Organization**: Tasks are grouped by user story and priority to support incremental implementation and independent validation. Tests are included because the specification defines independent tests and the plan and contract prescribe unit/contract coverage.

## Format

- Every task uses `- [ ] T### [P?] [US?] Description with exact file path(s)`.
- `[P]` means the task can proceed in parallel with other marked tasks in its phase because it edits separate files and has no unmet task dependency.
- `[US#]` labels identify the corresponding user-story phase. Setup, foundational, and polish tasks do not carry a story label.

## Path Conventions

- C++23 named-module library sources: `src/types/`
- GoogleTest unit tests: `tests/unit/`
- CMake registration: `src/CMakeLists.txt` and `tests/CMakeLists.txt`
- Feature design and validation documents: `specs/003-phase2-type-enhancements/`

## Phase 1: Setup

**Purpose**: Register the planned module and test source files in the existing CMake targets.

- [X] T001 [P] Update `src/CMakeLists.txt` to register all new Phase 2 module interface and implementation units and the modified existing module sources listed in [plan.md](./plan.md).
- [X] T002 [P] Update `tests/CMakeLists.txt` to register all new Phase 2 unit-test files and the modified regression suites listed in [plan.md](./plan.md).

---

## Phase 2: Foundational

**Purpose**: Add shared facilities required by the type implementations. Complete these tasks before starting user-story implementation.

- [X] T003 [P] Add shared diagnostic construction and `%1`/`%2` substitution support for the exact required messages in `src/types/detail/diagnostics.cppm`.
- [X] T004 [P] Define the 16 `TypeId` enumerators in the mandated order and map each to its exact stable name in `src/types/type_id.cppm` and `src/types/type_id.cpp`.
- [X] T005 [P] Add constructor-stored values-comparable state and its accessor to `DataType` and `DataTypeCategory` in `src/types/data_type.cppm`, `src/types/data_type.cpp`, `src/types/data_type_category.cppm`, and `src/types/data_type_category.cpp`.

**Checkpoint**: Shared identifiers, diagnostics, and comparability storage are ready for story implementation.

---

## Phase 3: User Story 1 - Preserve Existing Type Behavior (Priority: P1) 🎯 MVP

**Goal**: Preserve observable identity, properties, descriptions, levels, predefined forms, entry points, and compatibility for Integer, Float, String, List, and Sequence.

**Independent Test**: Recreate each Phase 1 type and compare its identity, description, level, predefined forms, and compatibility decisions with the established Phase 1 behavior.

### Tests for User Story 1

> Update and run these regression cases before changing the existing type modules.

- [X] T006 [US1] Preserve regression assertions for identity, descriptions, levels, predefined forms, and compatibility in `tests/unit/integer_type_tests.cpp`, `tests/unit/float_type_tests.cpp`, `tests/unit/string_type_tests.cpp`, `tests/unit/list_type_tests.cpp`, and `tests/unit/sequence_type_tests.cpp`.

### Implementation for User Story 1

- [X] T007 [P] [US1] Add the required `kTypeId` and comparable-value behavior without changing existing public behavior in `src/types/primitive_types/integer_type.cppm` and `src/types/primitive_types/integer_type.cpp`.
- [X] T008 [P] [US1] Add the required `kTypeId` and comparable-value behavior without changing existing public behavior in `src/types/primitive_types/float_type.cppm` and `src/types/primitive_types/float_type.cpp`.
- [X] T009 [P] [US1] Add the required `kTypeId` and comparable-value behavior without changing existing public behavior in `src/types/primitive_types/string_type.cppm` and `src/types/primitive_types/string_type.cpp`.
- [X] T010 [P] [US1] Add the required `kTypeId` and comparable-value behavior without changing existing public behavior in `src/types/composite_types/list_type.cppm` and `src/types/composite_types/list_type.cpp`.
- [X] T011 [P] [US1] Add the required `kTypeId` and non-comparable-value behavior without changing existing public behavior in `src/types/composite_types/sequence_type.cppm` and `src/types/composite_types/sequence_type.cpp`.

**Checkpoint**: Existing type regression suites pass with their original observable behavior preserved.

---

## Phase 4: User Story 2 - Describe and Compare New Primitive Types (Priority: P1)

**Goal**: Add Boolean, Decimal, Date, Time, DateTime, and Duration definitions, constraints, compatibility rules, levels, and predefined forms.

**Independent Test**: Create constrained and unconstrained instances of each new primitive type; check their properties, levels, predefined forms, and representative compatible and incompatible pairs, including specified invalid definitions and diagnostics.

### Tests for User Story 2

> Write these cases before implementation and verify the new cases fail for the missing behavior.

- [X] T012 [P] [US2] Specify Boolean construction, same-type compatibility, Access level, comparability, and predefined form in `tests/unit/boolean_type_tests.cpp`.
- [X] T013 [P] [US2] Specify Decimal normalization, integer digits, precision boundaries 1/65/66, scale validation, exact diagnostics, levels, compatibility, and predefined form in `tests/unit/decimal_type_tests.cpp`.
- [X] T014 [P] [US2] Specify Date construction, same-type compatibility, Access level, comparability, and predefined form in `tests/unit/date_type_tests.cpp`.
- [X] T015 [P] [US2] Specify Time mode names, mode-presence compatibility combinations, levels, comparability, and predefined forms in `tests/unit/time_type_tests.cpp`.
- [X] T016 [P] [US2] Specify DateTime mode names, mode-presence compatibility combinations, levels, comparability, and predefined forms in `tests/unit/date_time_type_tests.cpp`.
- [X] T017 [P] [US2] Specify Duration group/resolution validity, all group-resolution boundaries, exact diagnostics, equal-or-finer compatibility, levels, comparability, and predefined forms in `tests/unit/duration_type_tests.cpp`.

### Implementation for User Story 2

- [X] T018 [P] [US2] Implement `BooleanType`, `make_boolean()`, and `boolean()` in `src/types/primitive_types/boolean_type.cppm` and `src/types/primitive_types/boolean_type.cpp`.
- [X] T019 [P] [US2] Implement `DecimalType` with precision in 1..65, nonnegative scale, precision-without-scale normalized to scale 0, and `integer_digits = precision - scale`; use these exact diagnostics: “A decimal's precision has to be greater than or equal to 1”, “Must specify a precision when specifying a scale.”, “The scale %1 is greater than the precision %2.”, and “The precision %1 is greater than the maximum precision of 65.” Apply FR-008 compatibility and add `decimal()` in `src/types/primitive_types/decimal_type.cppm` and `src/types/primitive_types/decimal_type.cpp`.
- [X] T020 [P] [US2] Implement `DateType`, `make_date()`, and `date()` in `src/types/primitive_types/date_type.cppm` and `src/types/primitive_types/date_type.cpp`.
- [X] T021 [P] [US2] Implement Duration with YearToMonth/DayToSecond groups and Year, Month, Day, Hour, Minute, Second, Millisecond, Microsecond, Nanosecond resolutions; reject resolution without a group with “Duration resolution specified without a specified duration unit group.”, reject YearToMonth with Day..Nanosecond using “Duration resolution %1 is not compatible with a year-to-month duration.”, and reject DayToSecond with Year/Month using “Duration resolution %1 is not compatible with a day-to-second duration.” Apply equal-or-finer FR-012 compatibility and add all three predefined forms in `src/types/primitive_types/duration_type.cppm` and `src/types/primitive_types/duration_type.cpp`.
- [X] T022 [US2] Implement the shared `TimeMode` enum and exact `Local`/`Zoned` name mapping in `src/types/time_mode.cppm` and `src/types/time_mode.cpp`.
- [X] T023 [P] [US2] Implement `TimeType` with optional Local/Zoned mode, Access level iff specified (otherwise Compare), unconstrained requirements accepting either mode, mode-specific requirements accepting only the same provided mode, and all three predefined forms in `src/types/primitive_types/time_type.cppm` and `src/types/primitive_types/time_type.cpp`.
- [X] T024 [P] [US2] Implement `DateTimeType` with optional Local/Zoned mode, Access level iff specified (otherwise Compare), unconstrained requirements accepting either mode, mode-specific requirements accepting only the same provided mode, and all three predefined forms in `src/types/primitive_types/date_time_type.cppm` and `src/types/primitive_types/date_time_type.cpp`.

**Checkpoint**: Primitive type tests pass for valid and invalid definitions, levels, comparability, compatibility, and predefined accessors.

---

## Phase 5: User Story 3 - Describe and Compare New Composite Types (Priority: P1)

**Goal**: Add Set and Map constraints, ordering, validation, compatibility, levels, comparability, and predefined forms.

**Independent Test**: Create ordered and unordered Sets and Maps with partial and complete constraints; check descriptions, levels, comparability, rejection diagnostics, and compatibility.

### Tests for User Story 3

> Write these cases before implementation and verify the new cases fail for the missing behavior.

- [X] T025 [P] [US3] Specify Set construction, ordering names, optional element constraints, compatibility, levels, comparability, ordered non-comparable rejection, exact diagnostic, and predefined forms in `tests/unit/set_type_tests.cpp`.
- [X] T026 [P] [US3] Specify Map construction, ordering names, optional key/value constraints, compatibility, levels, comparability, ordered non-comparable key rejection, exact diagnostic, and predefined forms in `tests/unit/map_type_tests.cpp`.

### Implementation for User Story 3

- [X] T027 [US3] Implement the shared `Ordering` enum with exactly `Ordered` and `Unordered` and map them to those exact display names in `src/types/ordering.cppm` and `src/types/ordering.cpp`.
- [X] T028 [P] [US3] Implement `SetType` with optional element type and ordering; reject an ordered Set with a specified non-comparable element using “An ordered set requires an element type that is comparable, but the specified element type %1 is not supported for comparison.”; require each specified required element type and ordering to be present and satisfied; set Access level only when both are specified and the element type is Access; set comparability only when ordered with a specified comparable element; add unconstrained/ordered/unordered forms in `src/types/composite_types/set_type.cppm` and `src/types/composite_types/set_type.cpp`.
- [X] T029 [P] [US3] Implement `MapType` with optional key type, value type, and key ordering; reject an ordered Map with a specified non-comparable key using “An ordered map requires a key type that is comparable, but the specified key type %1 is not supported for comparison.”; require each specified required key/value type and ordering to be present and satisfied; set Access level only when all three constraints are specified and both types are Access; set comparability only when both types are specified and comparable; add unconstrained/ordered/unordered forms in `src/types/composite_types/map_type.cppm` and `src/types/composite_types/map_type.cpp`.

**Checkpoint**: Set and Map tests pass for partial constraints, ordering, comparability, diagnostics, compatibility, and predefined forms.

---

## Phase 6: User Story 4 - Inspect Types and Their Categories (Priority: P2)

**Goal**: Add typed content access, complete comparability reporting, and expanded category membership and constraints.

**Independent Test**: Request matching and mismatching type contents, verify all 16 stable names, inspect category membership and constraints, and compare the results with the defined comparability matrix.

### Tests for User Story 4

> Write these cases before implementation and verify the new cases fail for the missing behavior.

- [X] T030 [P] [US4] Specify all 16 stable identifier names and their required order in `tests/unit/type_identity_tests.cpp`.
- [X] T031 [P] [US4] Specify matching `as<T>()` access for all 16 type kinds and exact mismatch exceptions naming both types in `tests/unit/type_as_tests.cpp`.
- [X] T032 [P] [US4] Specify the complete comparability matrix, including constraint-dependent Collection, Set, and Map cases, in `tests/unit/values_comparable_tests.cpp`.
- [X] T033 [P] [US4] Specify the complete level matrix for existing and new types in `tests/unit/type_level_tests.cpp`.
- [X] T034 [P] [US4] Specify expanded category membership and constrained List/Sequence/Set/Map behavior, including the Map value-type rule, in `tests/unit/category_tests.cpp`.
- [X] T035 [P] [US4] Specify compatibility behavior across existing and new kinds, including category comparisons and nested composite constraints, in `tests/unit/compatibility_tests.cpp`.
- [X] T036 [P] [US4] Specify the exact properties of all 18 new predefined forms in `tests/unit/predefined_types_tests.cpp`.

### Implementation for User Story 4

- [X] T037 [US4] Implement `Type::as<T>()` so matching concrete/category requests return `const T&` and mismatches throw `std::invalid_argument` with exactly `Type object's type is [actual], not [requested].`; forward `values_comparable()` from the contained content in `src/types/type.cppm` and `src/types/type.cpp`.
- [X] T038 [P] [US4] Set Numeric members to exactly Integer, Float, and Decimal and mark Numeric values comparable in `src/types/categories/numeric_category.cppm` and `src/types/categories/numeric_category.cpp`.
- [X] T039 [P] [US4] Set Collection members to exactly List, Set, and Map; compare a Map's value type (not key type) to the optional category constraint; reject a constrained member without its applicable nested type; and mark Collection comparable iff its constraint is specified and comparable in `src/types/categories/collection_category.cppm` and `src/types/categories/collection_category.cpp`.
- [X] T040 [P] [US4] Set Sequenceable members to exactly List, Sequence, Set, and Map; compare a Map's value type (not key type) to the optional category constraint; reject a constrained member without its applicable nested type; and keep Sequenceable non-comparable in `src/types/categories/sequenceable_category.cppm` and `src/types/categories/sequenceable_category.cpp`.

**Checkpoint**: Type inspection, stable-name, comparability, category, compatibility, level, and predefined-form tests pass.

---

## Phase 7: Polish & Cross-Cutting Validation

**Purpose**: Validate the complete feature against the documented build and test workflow.

- [X] T041 Run the configure, build, and full test commands from `specs/003-phase2-type-enhancements/quickstart.md` using the `windows-debug` preset and resolve any Phase 2 regressions.

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No prerequisites; registers source files and test files in separate CMake lists.
- **Foundational (Phase 2)**: Depends on Setup; blocks all user-story implementation.
- **User Story 1 (Phase 3)**: Depends on Foundation; establishes and verifies preservation of existing types.
- **User Story 2 (Phase 4)**: Depends on Foundation; independent of User Story 1 implementation.
- **User Story 3 (Phase 5)**: Depends on Foundation; independent of User Story 1 and User Story 2 implementation.
- **User Story 4 (Phase 6)**: Depends on Foundation and the concrete types from User Stories 1–3; inspection and category coverage spans all supported types.
- **Polish (Phase 7)**: Depends on all selected stories.

### User Story Dependencies

```text
Setup → Foundation ─┬→ US1 ─┐
                    ├→ US2 ─┼→ US4 → Polish
                    └→ US3 ─┘
```

US1, US2, and US3 may proceed independently after Foundation. US4 integrates their type definitions and is therefore scheduled after them.

### Parallel Opportunities

- T001 and T002 can run in parallel because they update separate CMake files.
- T003, T004, and T005 can run in parallel because they update separate shared module files.
- US1 implementation tasks T007–T011 can run in parallel after T006.
- US2 test tasks T012–T017 can run in parallel. Implementations T018–T021 can run in parallel; T022 must precede T023 and T024, which can then run in parallel.
- US3 test tasks T025 and T026 can run in parallel. T027 must precede T028 and T029, which can then run in parallel.
- US4 test tasks T030–T036 can run in parallel. After all concrete type modules are available, T038–T040 can run in parallel; T037 is a separate Type API change.

## Parallel Examples

### User Story 1

```text
After T006:
Task: T007 Integer module in src/types/primitive_types/integer_type.cppm and integer_type.cpp
Task: T008 Float module in src/types/primitive_types/float_type.cppm and float_type.cpp
Task: T009 String module in src/types/primitive_types/string_type.cppm and string_type.cpp
Task: T010 List module in src/types/composite_types/list_type.cppm and list_type.cpp
Task: T011 Sequence module in src/types/composite_types/sequence_type.cppm and sequence_type.cpp
```

### User Story 2

```text
Run T012–T017 test tasks concurrently.
After those tests are specified, run T018–T021 concurrently.
Then run T022; after it completes, run T023 and T024 concurrently.
```

### User Story 3

```text
Run T025 and T026 test tasks concurrently.
After the tests are specified, run T027; then run T028 and T029 concurrently.
```

### User Story 4

```text
Run T030–T036 test tasks concurrently.
After US1–US3 type modules are complete, run T037–T040 concurrently where the Type API and category files are assigned to separate workers.
```

## Implementation Strategy

### MVP First (User Story 1)

1. Complete Setup and Foundation.
2. Complete User Story 1 and run its existing-type regression suites.
3. Stop and validate preservation before adding new type behavior.

### Incremental Delivery

1. Add primitive types in User Story 2 and validate their standalone contracts.
2. Add Set and Map in User Story 3 and validate their standalone contracts.
3. Integrate typed inspection, comparability, and categories in User Story 4.
4. Run the full `windows-debug` quickstart workflow before delivery.

---

## Phase 8: Convergence

- [X] T042 Remove spec requirement references (for example "(FR-002)") from Doxygen API comments, keeping such references only in implementation comments, in `src/types/type_id.cppm`, `src/types/type.cppm`, `src/types/data_type.cppm`, `src/types/data_type_category.cppm`, `src/types/categories/numeric_category.cppm`, `src/types/categories/collection_category.cppm`, and `src/types/categories/sequenceable_category.cppm` per plan: comment constraints (contradicts)
