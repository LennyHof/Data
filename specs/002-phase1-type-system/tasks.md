---
description: "Implementation tasks for the Phase 1 Type System"
---

# Tasks: Phase 1 Type System

**Input**: Design documents from `specs/002-phase1-type-system/`

**Prerequisites**: `plan.md`, `spec.md`, `research.md`, `data-model.md`, `contracts/`

**Tests**: Include GoogleTest tasks because the plan and quickstart specify GoogleTest/CTest validation and the constitution requires proportionate automated checks.

**Organization**: Tasks are grouped by user story. Shared modules and build infrastructure are established before story work.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Tasks marked `[P]` touch independent files and can proceed in parallel once their stated prerequisites are complete.
- **[Story]**: User-story tasks use `[US1]` through `[US4]`.
- Every task names its target file or files.

## Phase 1: Setup

**Purpose**: Establish the reproducible C++23 library and test build described in `plan.md`.

- [X] T001 Create the top-level CMake project with C++23 module scanning and the `windows-debug` configure/build/test preset in `CMakeLists.txt` and `CMakePresets.json`.
- [X] T002 Define the `data_library` static target and its module file set in `src/CMakeLists.txt`, and register the GoogleTest/CTest test target in `tests/CMakeLists.txt`.

## Phase 2: Foundational

**Purpose**: Create shared types and interfaces required by all user stories.

- [X] T003 [P] Define the ordered `TypeId` and `TypeLevel` enums in `src/types/type_id.cppm` and `src/types/type_level.cppm`.
- [X] T004 [P] Implement the shared storage mode/value type in `src/types/storage.cppm`, including required/forbidden value validation, positive-count validation, and the mandated FR-029 diagnostics.
- [X] T005 Define the `DataType`, `PrimitiveType`, `CompositeType`, and `DataTypeCategory` abstract interfaces in `src/types/data_type.cppm`, `src/types/primitive_type.cppm`, `src/types/composite_type.cppm`, and `src/types/data_type_category.cppm`; provide the thread-safe one-time description cache in `src/types/data_type.cppm`.
- [X] T006 Define the immutable `Type` wrapper in `src/types/type.cppm`, enforcing exactly one data type or category and exposing read-only identity, level, description, and compatibility interfaces.
- [X] T007 Define `CompatibilityResult` and the shared compatibility-report interface in `src/types/compatibility.cppm`, with empty details on success and a first-failure result on incompatibility.

**Checkpoint**: Build the shared module interfaces before implementing user-story modules.

## Phase 3: User Story 1 - Describe Supported Types (Priority: P1) 🎯 MVP

**Goal**: Construct the five concrete data types and three categories, with their supported properties and predefined forms.

**Independent Test**: Construct each initial primitive, composite, and category type; inspect its properties and predefined form; check representative reported levels.

### Tests for User Story 1

- [X] T008 [P] [US1] Add Integer construction, property-boundary, and predefined-form tests in `tests/unit/integer_type_tests.cpp`.
- [X] T009 [P] [US1] Add Float construction, property-boundary, and predefined-form tests in `tests/unit/float_type_tests.cpp`.
- [X] T010 [P] [US1] Add String construction, storage-mode, encoding, and predefined-form tests in `tests/unit/string_type_tests.cpp`.
- [X] T011 [P] [US1] Add List construction, element/storage property, and predefined-form tests in `tests/unit/list_type_tests.cpp`.
- [X] T012 [P] [US1] Add Sequence construction, optional element-type, and predefined-form tests in `tests/unit/sequence_type_tests.cpp`.
- [X] T013 [P] [US1] Add category construction, membership-definition, and unconstrained predefined-form tests in `tests/unit/category_tests.cpp`.
- [X] T014 [P] [US1] Add a complete inventory test for all predefined type forms in `tests/unit/predefined_types_tests.cpp`.

### Implementation for User Story 1

- [X] T015 [P] [US1] Implement Integer encoding/storage properties, construction, Access/Compare classification, FR-005 description rendering, and all required predefined Integer accessors in `src/types/primitive_types/integer_type.cppm`.
- [X] T016 [P] [US1] Implement Float storage properties, construction, Access/Compare classification, FR-005 description rendering, and all required predefined Float accessors in `src/types/primitive_types/float_type.cppm`.
- [X] T017 [P] [US1] Implement String encoding/storage properties, construction, Access/Compare classification, FR-005 description rendering, and the required predefined String accessors in `src/types/primitive_types/string_type.cppm`.
- [X] T018 [P] [US1] Implement List element/storage properties, construction, Access/Compare classification, recursive FR-005 description rendering, and the unspecified List accessor in `src/types/composite_types/list_type.cppm`.
- [X] T019 [P] [US1] Implement Sequence element properties, construction, Access/Compare classification, recursive FR-005 description rendering, and the unspecified Sequence accessor in `src/types/composite_types/sequence_type.cppm`.
- [X] T020 [P] [US1] Implement Numeric, Collection, and Sequenceable memberships, optional element constraints, Compare levels, FR-005 descriptions, and unconstrained accessors in `src/types/categories/numeric_category.cppm`, `src/types/categories/collection_category.cppm`, and `src/types/categories/sequenceable_category.cppm`.

**Checkpoint**: User Story 1 can construct each supported type and category with the required initial properties and predefined forms.

## Phase 4: User Story 2 - Compare Provided and Required Types (Priority: P1)

**Goal**: Determine compatibility across primitive, composite, and category types, including recursive checks and required invalid-definition diagnostics.

**Independent Test**: Evaluate compatible and incompatible provided/required type pairs, including each documented edge class; inspect the first failure details and the exact diagnostic for invalid definitions.

### Tests for User Story 2

- [X] T021 [P] [US2] Add representative cross-kind, detailed-result, success-with-empty-details, and first-failure compatibility tests in `tests/unit/compatibility_tests.cpp`.
- [X] T022 [P] [US2] Add Integer encoding and provided-width-versus-required-width compatibility cases in `tests/unit/integer_type_tests.cpp`.
- [X] T023 [P] [US2] Add Float storage-direction compatibility cases in `tests/unit/float_type_tests.cpp`.
- [X] T024 [P] [US2] Add String property-presence, exact storage-match, UTF-8/Fixed-Size rejection, FR-029 storage-value diagnostics, and FR-030 rejected-construction cases in `tests/unit/string_type_tests.cpp`.
- [X] T025 [P] [US2] Add List/Sequence recursive element compatibility, exact List storage-match, missing-element rejection, FR-029 storage-value diagnostics, and FR-030 rejected-construction cases in `tests/unit/list_type_tests.cpp` and `tests/unit/sequence_type_tests.cpp`.
- [X] T026 [P] [US2] Add category membership, category-subset, and element-constraint compatibility cases in `tests/unit/category_tests.cpp`.

### Implementation for User Story 2

- [X] T027 [US2] Implement provided-versus-required compatibility dispatch and the `is_compatible_with`/`check_compatibility` behavior in `src/types/compatibility.cppm` and `src/types/type.cppm`.
- [X] T028 [P] [US2] Implement Integer and Float property compatibility, including encoding equality and the specified storage-width direction, in `src/types/primitive_types/integer_type.cppm` and `src/types/primitive_types/float_type.cppm`.
- [X] T029 [P] [US2] Implement String property-presence and exact storage-mode/value compatibility in `src/types/primitive_types/string_type.cppm`.
- [X] T030 [P] [US2] Implement List and Sequence recursive element compatibility, applying all provided/required rules at each nested level, in `src/types/composite_types/list_type.cppm` and `src/types/composite_types/sequence_type.cppm`.
- [X] T031 [P] [US2] Implement category membership/subset compatibility and required element-constraint checks for every included concrete type or category in `src/types/categories/numeric_category.cppm`, `src/types/categories/collection_category.cppm`, and `src/types/categories/sequenceable_category.cppm`.
- [X] T032 [US2] Implement the exact FR-012, FR-017, and FR-029 invalid-definition diagnostics in `src/types/primitive_types/string_type.cppm`, `src/types/composite_types/list_type.cppm`, and `src/types/storage.cppm`.
- [X] T033 [US2] Implement first-incompatibility details using the FR-005 descriptions delivered in US1 and a nested element-position path, with no diagnostic details on success, in `src/types/compatibility.cppm`.

**Checkpoint**: User Story 2 returns the specified compatibility result and first failure details for all compatibility cases.

## Phase 5: User Story 3 - Use Fully Defined Types (Priority: P2)

**Goal**: Make Compare versus Access classification precise for primitive, composite, and category types.

**Independent Test**: Classify fully specified, incomplete, category-containing, and nested types; ensure only Access-level data types are identified as eligible for schema and variable initialization use.

- [X] T034 [P] [US3] Add a full type-level decision matrix covering every type kind, missing required properties, categories, and nested element levels in `tests/unit/type_level_tests.cpp`.
- [X] T035 [US3] Verify and complete the per-kind Access/Compare rules and their read-only exposure through `Type::level()` in `src/types/type.cppm`, `src/types/primitive_types/integer_type.cppm`, `src/types/primitive_types/float_type.cppm`, `src/types/primitive_types/string_type.cppm`, `src/types/composite_types/list_type.cppm`, and `src/types/composite_types/sequence_type.cppm`.

## Phase 6: User Story 4 - Identify and Inspect Types (Priority: P2)

**Goal**: Expose stable identifiers, exact short names, complete deterministic descriptions, and immutable type information.

**Independent Test**: Obtain each identifier and short name, compare complete and partial descriptions against FR-005's format, and confirm the public interface exposes no mutation.

- [X] T036 [P] [US4] Add identifier ordering, exact short-name, description-format, `None`-marker, nested-description, and read-only identity tests in `tests/unit/type_identity_tests.cpp`.
- [X] T037 [US4] Implement the exact FR-003 short names and stable read-only identifier accessors in `src/types/type_id.cppm` and `src/types/type.cppm`.
- [X] T038 [US4] Add repeated and concurrent first-description-request tests for the cache and immutable identity in `tests/unit/type_identity_tests.cpp`.

## Phase 7: Polish & Cross-Cutting Concerns

**Purpose**: Bring design documentation into sync with the clarified spec and validate the documented build workflow.

- [X] T039 Update `specs/002-phase1-type-system/data-model.md` and `specs/002-phase1-type-system/contracts/type-system-api.md` to reflect FR-005's exact description format, FR-006 success/failure details, FR-029 validation and diagnostics, and FR-030 rejected-construction guarantees.
- [X] T040 Reconcile the predefined-type and functional-requirement counts, update the test-file inventory, and align the scope/decisions/scenarios in `specs/002-phase1-type-system/plan.md`, `specs/002-phase1-type-system/research.md`, and `specs/002-phase1-type-system/quickstart.md` to match the current spec and `tests/unit/type_level_tests.cpp`.
- [X] T041 Run the `windows-debug` configure, build, and CTest workflow from `specs/002-phase1-type-system/quickstart.md`; resolve any build, module-scanning, or test failures in the relevant `CMakeLists.txt`, `CMakePresets.json`, `src/types/`, or `tests/unit/` files.

## Dependencies & Execution Order

### Phase dependencies

- **Setup (Phase 1)**: No prerequisites.
- **Foundational (Phase 2)**: Requires Setup. All story phases depend on the shared modules and test target.
- **US1 (Phase 3)**: Requires Foundational. US1 supplies the type instances used by later stories.
- **US2 (Phase 4)**: Requires US1's concrete types and categories.
- **US3 (Phase 5)**: Requires US1's type model; its level checks can run independently from US2 compatibility work.
- **US4 (Phase 6)**: Requires US1's concrete types; description tests can run independently from US2 after the shared type interface is available.
- **Polish (Phase 7)**: Run after the story implementations; the documentation alignment task may proceed alongside story implementation once the interfaces settle.

### Story completion order

`Setup → Foundational → US1 → (US2, US3, US4) → Polish`

US2, US3, and US4 depend on the shared type model from US1 but do not depend on one another.

### Parallel execution examples

- **Setup**: T001 then T002 (the library/test targets require the top-level project).
- **Foundational**: T003 and T004 can run in parallel; T005, T006, and T007 build on the shared identifiers and storage definitions.
- **US1**: T015–T020 operate on separate concrete-type module files after the shared interfaces exist. Their corresponding test files T008–T014 can be developed in parallel.
- **US2**: T022–T026 and T028–T031 can proceed by type area after T027 defines the shared dispatch/result contract. T033 uses the FR-005 descriptions implemented in US1.
- **US3/US4**: T034 can be prepared independently; T036–T038 work in separate test/description concerns after US1.

## Implementation Strategy

- Complete Setup and Foundational first so every story has a buildable module/test framework.
- Deliver the MVP with US1: construct all initial type kinds, properties, type levels, and predefined forms.
- Add compatibility and diagnostics in US2, then validate level semantics (US3) and identity/descriptions (US4).
- Keep each story independently testable with its corresponding GoogleTest targets and CTest workflow.
- Finish by aligning design artifacts and running the quickstart configure/build/test sequence.
