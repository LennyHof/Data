---
description: "Implementation tasks for the Phase 1 Type System"
---

# Tasks: Phase 1 Type System

**Input**: Design documents from `specs/002-phase1-type-system/`

**Prerequisites**: `plan.md`, `spec.md`, `research.md`, `data-model.md`, `contracts/type-system-api.md`, `quickstart.md`

**Tests**: Test tasks are included because the plan mandates GoogleTest/CTest validation and the constitution requires proportionate automated checks before delivery.

**Organization**: Tasks are grouped by user story. Shared modules and build infrastructure come first; each story phase is an independently testable increment.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Touches different files than other incomplete tasks and can proceed in parallel once its phase prerequisites are met.
- **[Story]**: User-story tasks use `[US1]` through `[US4]`.
- Every task names its target file or files.

## Phase 1: Setup

**Purpose**: Establish the reproducible C++23 module build and test harness described in `plan.md` and `research.md` (R1, R6).

- [X] T001 Create the top-level CMake project in `CMakeLists.txt` (CMake ≥ 3.28, `CXX_STANDARD 23`, `CXX_STANDARD_REQUIRED ON`, `CXX_SCAN_FOR_MODULES ON`) and the `windows-debug` configure/build/test presets (MSVC v143, Ninja or Visual Studio generator) in `CMakePresets.json`.
- [X] T002 [P] Define the `data_library` static target in `src/CMakeLists.txt`: list every `.cppm` interface unit and internal partition through `target_sources(... FILE_SET CXX_MODULES ...)` and every `.cpp` module implementation unit as an ordinary source. Create minimal placeholder source files for the listed module units so CMake configuration can succeed; later tasks replace these placeholders with implementations.
- [X] T003 [P] Register GoogleTest via `FetchContent` at pinned tag `v1.15.2` and discover the `tests/unit/` test sources with CTest/`gtest_discover_tests` in `tests/CMakeLists.txt`. Create a minimal smoke-test source so the test executable can be configured and discovered; later test tasks add the feature tests.

**Checkpoint**: `cmake --preset windows-debug` configures, and the placeholder test is discoverable. Full module compilation and feature-test validation occur after their corresponding source files are implemented.

## Phase 2: Foundational

**Purpose**: Shared enums, internal detail module, storage descriptor, abstract bases, and the `Type` wrapper that every user story requires.

- [X] T004 [P] Define the `TypeId` enum ordered primitive → composite → category (FR-002) and export `type_id_name` in `src/types/type_id.cppm`; implement the mapping to the exact stable names `Integer`, `Float`, `String`, `List`, `Sequence`, `Numeric`, `Collection`, `Sequenceable` (FR-003) in `src/types/type_id.cpp`.
- [X] T005 [P] Define the `TypeLevel` enum (`Compare`, `Access`) in `src/types/type_level.cppm`.
- [X] T006 [P] Create the library-internal `data.detail` module: primary interface aggregating the partitions in `src/types/detail/detail.cppm`; the thread-safe one-time description cache (`std::once_flag`/`std::call_once`) in partition `src/types/detail/lazy_description.cppm`; the mandated diagnostic text and `std::invalid_argument` throw helpers in partition `src/types/detail/diagnostics.cppm`.
- [X] T007 Implement `Storage` in `src/types/storage.cppm` with `Mode` (`FixedSize`, `FixedCapacity`, `InitialCapacity`, `VariableSize`), a `value` that is "required for FixedSize, FixedCapacity, InitialCapacity; must be absent for VariableSize", and equality on mode and value; implement validation and mode-name rendering in `src/types/storage.cpp`, rejecting a zero value with `Storage size or capacity must be greater than zero`, a missing sized-mode value with `Fixed Size storage is specified, but not its size`, `Fixed Capacity storage is specified, but not its capacity`, or `Initial Capacity storage is specified, but not its capacity`, and a Variable Size value with `Variable Size storage does not accept a size or capacity value` (FR-029).
- [X] T008 Define the abstract bases: `DataType` (kind, constructor-stored level, cached lazy description, compatibility hooks) in `src/types/data_type.cppm` with non-trivial definitions in `src/types/data_type.cpp`; `PrimitiveType` in `src/types/primitive_type.cppm`; `CompositeType` in `src/types/composite_type.cppm`; `DataTypeCategory` (nonempty member set, stored `Compare` level, cached lazy description) in `src/types/data_type_category.cppm` with definitions in `src/types/data_type_category.cpp`.
- [X] T009 [P] Define `CompatibilityResult` (`compatible` bool; `details` string that is "empty when compatible" and reports the first incompatibility found on failure) in `src/types/compatibility.cppm`.
- [X] T010 Define the immutable, non-copyable `Type` in `src/types/type.cppm` (deleted copy constructor and copy assignment; `std::unique_ptr` ownership of exactly one data type or one category, never both; no name accessor) exposing `id()`, `level()`, `describe()`, `is_compatible_with()`, and `check_compatibility()`, with non-trivial definitions in `src/types/type.cpp` (FR-001, FR-004).

**Checkpoint**: All shared module interfaces compile; user-story phases can begin.

## Phase 3: User Story 1 - Describe Supported Types (Priority: P1) 🎯 MVP

**Goal**: Construct the five concrete data types and three categories with their supported properties, constructor-computed levels, FR-005 descriptions, and the 20 predefined forms.

**Independent Test**: Define each initial primitive, composite, and category type, inspect its identifying information, properties, and predefined forms, and confirm each reports the expected level.

### Tests for User Story 1

- [X] T011 [P] [US1] Add Integer construction, optional encoding/storage property, level, description, and predefined-form tests in `tests/unit/integer_type_tests.cpp`.
- [X] T012 [P] [US1] Add Float construction, optional storage property, level, description, and predefined-form tests in `tests/unit/float_type_tests.cpp`.
- [X] T013 [P] [US1] Add String construction, encoding and storage-mode property, level, description, and predefined-form tests in `tests/unit/string_type_tests.cpp`.
- [X] T014 [P] [US1] Add List construction, element-type/storage property, level, recursive-description, and predefined-form tests in `tests/unit/list_type_tests.cpp`.
- [X] T015 [P] [US1] Add Sequence construction, optional element-type, level, and predefined-form tests in `tests/unit/sequence_type_tests.cpp`.
- [X] T016 [P] [US1] Add Numeric, Collection, and Sequenceable construction, membership-definition, element-constraint property, Compare-level, and unconstrained predefined-form tests in `tests/unit/category_tests.cpp`.
- [X] T017 [P] [US1] Add a complete inventory test for all 20 predefined type forms from the spec's Predefined Types table in `tests/unit/predefined_types_tests.cpp`.

### Implementation for User Story 1

- [X] T018 [P] [US1] Implement `IntegerType` in `src/types/primitive_types/integer_type.cppm` and `src/types/primitive_types/integer_type.cpp`: optional `Signed`/`Unsigned` encoding, optional `B8`/`B16`/`B32`/`B64` storage (FR-009), constructor-stored level that is "`Access` only when both `encoding` and `storage` are specified, otherwise `Compare`" (FR-022), FR-005 description, the `make_integer` factory, and the predefined accessors `integer()`, `int8()`–`int64()`, `uint8()`–`uint64()` returning `std::shared_ptr<const Type>` (FR-013).
- [X] T019 [P] [US1] Implement `FloatType` in `src/types/primitive_types/float_type.cppm` and `src/types/primitive_types/float_type.cpp`: optional `B32`/`B64` storage (FR-010), level `Access` only when storage is specified (FR-022), FR-005 description, the `make_float` factory, and the predefined accessors `floating()`, `float32()`, `float64()` (FR-013).
- [X] T020 [P] [US1] Implement `StringType` in `src/types/primitive_types/string_type.cppm` and `src/types/primitive_types/string_type.cpp`: optional `Byte`/`Utf8` encoding and optional `Storage` (FR-011); reject `Utf8` + `FixedSize` with exactly `Fixed-sized storage is unavailable for UTF-8 strings` (FR-012); level `Access` only when both encoding and storage are specified (FR-022); FR-005 description; the `make_string` factory and the predefined accessors `string()`, `byte_string()`, `utf8_string()` (FR-013).
- [X] T021 [P] [US1] Implement `ListType` in `src/types/composite_types/list_type.cppm` and `src/types/composite_types/list_type.cpp`: optional `std::shared_ptr<const Type>` element type and optional `Storage` (FR-015); reject storage without an element type with exactly `List storage is specified, but not element type` (FR-017); level `Access` only when storage is specified and the element type is Access-level (FR-023); recursive FR-005 description; the `make_list` factory and the predefined accessor `list()` (FR-018).
- [X] T022 [P] [US1] Implement `SequenceType` in `src/types/composite_types/sequence_type.cppm` and `src/types/composite_types/sequence_type.cpp`: optional element type, no storage property (FR-019); level `Access` only when the element type is specified and Access-level (FR-023); recursive FR-005 description; the `make_sequence` factory and the predefined accessor `sequence()` (FR-020).
- [X] T023 [P] [US1] Implement `NumericCategory` (members Integer and Float, no properties, description renders as the type ID name alone, stored `Compare` level) with the `make_numeric` factory and predefined accessor `numeric()` in `src/types/categories/numeric_category.cppm` and `src/types/categories/numeric_category.cpp` (FR-024, FR-028).
- [X] T024 [P] [US1] Implement `CollectionCategory` (member List, optional element-type constraint, stored `Compare` level) with the `make_collection` factory and predefined accessor `collection()` in `src/types/categories/collection_category.cppm` and `src/types/categories/collection_category.cpp` (FR-025, FR-028).
- [X] T025 [P] [US1] Implement `SequenceableCategory` (members List and Sequence, optional element-type constraint, stored `Compare` level) with the `make_sequenceable` factory and predefined accessor `sequenceable()` in `src/types/categories/sequenceable_category.cppm` and `src/types/categories/sequenceable_category.cpp` (FR-026, FR-028).

**Checkpoint**: Every supported type and category can be constructed, described, and inspected with its predefined forms; US1 tests pass.

## Phase 4: User Story 2 - Compare Provided and Required Types (Priority: P1)

**Goal**: Provide the boolean and detailed provided-versus-required compatibility checks across primitive, composite, and category types, including recursive element checks, first-failure diagnostics, and invalid-definition rejection behavior.

**Independent Test**: Evaluate compatible and incompatible provided/required pairs for every documented edge class; inspect the first-failure details and the exact diagnostics for invalid definitions.

### Tests for User Story 2

- [X] T026 [P] [US2] Add cross-kind incompatibility, success-with-empty-details, first-incompatibility reporting, nested-element-position, and category-versus-concrete direction tests in `tests/unit/compatibility_tests.cpp` (FR-006..008, FR-014).
- [X] T027 [P] [US2] Add Integer encoding-match and provided-width-no-larger-than-required compatibility cases (smaller, equal, larger) in `tests/unit/integer_type_tests.cpp` (FR-009).
- [X] T028 [P] [US2] Add Float storage-direction compatibility cases in `tests/unit/float_type_tests.cpp` (FR-010).
- [X] T029 [P] [US2] Add String property-presence, exact storage mode-and-value match, FR-012 UTF-8/Fixed-Size rejection, FR-029 storage-value diagnostics, and FR-030 no-partial-type cases in `tests/unit/string_type_tests.cpp`.
- [X] T030 [P] [US2] Add List and Sequence recursive element compatibility, exact List storage-match, FR-017 missing-element rejection, FR-029 diagnostics, and FR-030 no-partial-type cases in `tests/unit/list_type_tests.cpp` and `tests/unit/sequence_type_tests.cpp` (FR-016, FR-019).
- [X] T031 [P] [US2] Add category membership, provided-category-subset, provided-category-versus-concrete-required, and element-constraint cases (including a provided type without an element type being incompatible) in `tests/unit/category_tests.cpp` (FR-007, FR-025..027).

### Implementation for User Story 2

- [X] T032 [US2] Implement the provided-versus-required compatibility dispatch behind `Type::is_compatible_with` and `Type::check_compatibility` in `src/types/type.cpp`, guaranteeing `is_compatible_with(r)` ⇔ `check_compatibility(r).compatible` (FR-006).
- [X] T033 [P] [US2] Implement Integer and Float property compatibility — encodings must match; provided storage width must be no larger than required; an unconstrained requirement accepts any provided type of the kind — in `src/types/primitive_types/integer_type.cpp` and `src/types/primitive_types/float_type.cpp` (FR-009, FR-010).
- [X] T034 [P] [US2] Implement String property compatibility — each required property must be present in the provided type and match; when both specify storage, "the storage mode and any associated numeric size or capacity value MUST match" — in `src/types/primitive_types/string_type.cpp` (FR-011).
- [X] T035 [P] [US2] Implement List and Sequence compatibility — element types compared recursively with all provided/required rules, including category rules, at each nesting level; List storage compared by exact mode and value; an unconstrained required Sequence accepts any Sequence — in `src/types/composite_types/list_type.cpp` and `src/types/composite_types/sequence_type.cpp` (FR-016, FR-019).
- [X] T036 [P] [US2] Implement category compatibility — a required category accepts a provided concrete type it includes; a provided category never satisfies a concrete required data type; category-versus-category requires the provided member set to be included in the required one; a required element constraint applies to every provided type the category includes, and a provided type without an element type is incompatible — in `src/types/categories/numeric_category.cpp`, `src/types/categories/collection_category.cpp`, and `src/types/categories/sequenceable_category.cpp` (FR-007, FR-025..027).
- [X] T037 [US2] Compose the first-incompatibility failure report — the FR-005 descriptions of the provided and required types at the failing position plus a statement of the nested element position when the failure is inside an element type, and no diagnostic details on success — using the `data.detail` diagnostics partition, in `src/types/type.cpp` and `src/types/detail/diagnostics.cppm` (FR-006).

**Checkpoint**: All compatibility cases from the spec's edge list and quickstart table produce the specified results; US2 tests pass.

## Phase 5: User Story 3 - Use Fully Defined Types (Priority: P2)

**Goal**: Make the Compare-versus-Access classification precise for every kind, including nested element levels and category-containing types.

**Independent Test**: Classify fully specified, partially specified, category-containing, and nested types and confirm each reports the level defined by FR-021..023 and FR-028.

- [X] T038 [P] [US3] Add a full type-level decision matrix covering every kind, each missing required property, categories, and nested element levels (including a Sequence with a Compare-level element) in `tests/unit/type_level_tests.cpp` (FR-021..023, FR-028).
- [X] T039 [US3] Verify and complete the constructor-computed per-kind Access/Compare rules and their read-only exposure through `Type::level()` in `src/types/type.cpp`, `src/types/primitive_types/integer_type.cpp`, `src/types/primitive_types/float_type.cpp`, `src/types/primitive_types/string_type.cpp`, `src/types/composite_types/list_type.cpp`, and `src/types/composite_types/sequence_type.cpp` (FR-021..023).

**Checkpoint**: The level matrix passes for all kinds; only Access-level data types qualify for schema and variable-initialization use.

## Phase 6: User Story 4 - Identify and Inspect Types (Priority: P2)

**Goal**: Expose stable identifiers, exact type ID names, complete deterministic descriptions with `None` markers, and immutable type information with cached descriptions.

**Independent Test**: Obtain each identifier's type ID name via `type_id_name`, compare complete and partial descriptions against FR-005's exact format, and confirm identity, properties, and level never change.

- [X] T040 [P] [US4] Add identifier-ordering, exact type-ID-name, FR-005 description-format (property order, `None` markers, storage rendering such as `Fixed Size(10)`, nested element descriptions), and read-only identity tests in `tests/unit/type_identity_tests.cpp` (FR-002..005).
- [X] T041 [US4] Add repeated and concurrent first-description-request tests confirming the one-time thread-safe cache returns the same description in `tests/unit/type_identity_tests.cpp`.
- [X] T042 [US4] Verify the exact FR-003 names in `src/types/type_id.cpp` and complete the cached description composition in `src/types/data_type.cpp` and `src/types/data_type_category.cpp` using the `data.detail` lazy-description partition in `src/types/detail/lazy_description.cppm` (FR-005).

**Checkpoint**: Identification and description behavior matches the contract's description section; US4 tests pass.

## Phase 7: Polish & Cross-Cutting Concerns

**Purpose**: Documentation quality, naming conventions, and end-to-end validation of the documented workflow.

- [X] T043 [P] Add or audit Doxygen comments (`@brief`, `@param`, `@return`, `@throws`) on every exported entity across all `.cppm` interface units in `src/types/`, following ASD-STE100/Zinsser style with no spec requirement references in API documentation (such references are allowed only in implementation comments).
- [X] T044 [P] Verify naming and terminology across `src/types/` and `tests/unit/`: the name function is `type_id_name` (no `short_name`), `Type` exposes no name accessor, and comments and documents use the term "supported types" for the initial types.
- [X] T045 Run the quickstart workflow — `cmake --preset windows-debug`, `cmake --build --preset windows-debug`, `ctest --preset windows-debug --output-on-failure` — and resolve any build, module-scanning, or test failures in `CMakeLists.txt`, `CMakePresets.json`, `src/`, or `tests/`.

## Dependencies & Execution Order

### Phase dependencies

- **Setup (Phase 1)**: No prerequisites. T001 first; T002 and T003 can then run in parallel.
- **Foundational (Phase 2)**: Requires Setup. T004–T006 and T009 are mutually parallel; T007 depends on T006 (diagnostics helpers); T008 depends on T004–T006; T010 depends on T004, T005, T008, and T009.
- **US1 (Phase 3)**: Requires Foundational. Supplies the concrete types, levels, descriptions, and predefined forms used by all later stories.
- **US2 (Phase 4)**: Requires US1's concrete types and categories. T032 precedes T033–T037.
- **US3 (Phase 5)**: Requires US1; independent of US2.
- **US4 (Phase 6)**: Requires US1; independent of US2 and US3.
- **Polish (Phase 7)**: T043 and T044 may start once interfaces settle; T045 runs last.

### Story completion order

`Setup → Foundational → US1 → (US2, US3, US4 in any order) → Polish`

US2, US3, and US4 all build on US1's type model but do not depend on one another.

### Parallel execution examples

- **Setup**: After T001, run T002 and T003 together.
- **Foundational**: Run T004, T005, T006, and T009 together; then T007 and T008; then T010.
- **US1**: Run all test tasks T011–T017 together; run all implementation tasks T018–T025 together (each pair of `.cppm`/`.cpp` files is independent).
- **US2**: Run test tasks T026–T031 together; after T032, run T033–T036 together, then T037.
- **US3/US4**: T038 and T040 can be written in parallel; T039 and T042 touch different implementation units than each other.
- **Polish**: T043 and T044 together, then T045.

## Implementation Strategy

- **MVP first**: Complete Setup, Foundational, and US1, then stop and validate — every supported type is constructible, describable, and level-classified with its predefined forms. This is a deliverable increment.
- **Incremental delivery**: Add US2 for the central compatibility decision, then US3 to harden level semantics and US4 to harden identity/description guarantees; each story keeps its own test files green independently.
- **Validation**: Finish with the Polish phase's documentation audit and the quickstart configure/build/`ctest` run, which exercises the full validation table in `quickstart.md`.
