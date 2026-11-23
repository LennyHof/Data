---
description: "Task list for Phase 3 Type System Refinements"
---

# Tasks: Phase 3 Type System Refinements

**Input**: Design documents from `/specs/004-phase3-type-refinements/`

**Prerequisites**: plan.md, spec.md, research.md, data-model.md, contracts/phase3-type-api.md, quickstart.md

**Tests**: Include focused GoogleTest coverage for hierarchy shape, concrete handles, narrowing, accessor IDs, cache behavior, and preserved Phase 2 semantics.

**Organization**: Tasks are grouped by user story so each story can be implemented and validated as an independent increment.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel when it uses different files and has no dependency on incomplete work
- **[Story]**: Maps the task to US1, US2, or US3
- Every task includes the exact file path or paths it changes

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Register the new module and test units with the existing build.

- [X] T001 Update src/CMakeLists.txt to add src/types/accessor_id.cppm and src/types/accessor_id.cpp to the data_library target
- [X] T002 Update tests/CMakeLists.txt to add tests/unit/type_hierarchy_tests.cpp, tests/unit/factory_result_tests.cpp, tests/unit/accessor_id_tests.cpp, and tests/unit/description_cache_tests.cpp to data_library_tests

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Reverse the common inheritance and ownership hierarchy before story-specific API work.

**CRITICAL**: No user story work can begin until this phase is complete.

- [X] T003 Refactor src/types/type.cppm so Type is an abstract immutable non-copyable polymorphic root, stores TypeId, TypeLevel, values comparability, one DescriptionCache, and declares virtual protected description and required-side compatibility hooks
- [X] T004 Refactor src/types/type.cpp to implement common id, level, description caching, values comparability, is_compatible_with, and required-side compatibility dispatch without owned variant content
- [X] T005 Refactor src/types/data_type.cppm and src/types/data_type.cpp so DataType derives from Type, initializes common state through Type, retains check_provided, and removes duplicated identity, level, comparability, and cache state
- [X] T006 Refactor src/types/data_type_category.cppm and src/types/data_type_category.cpp so DataTypeCategory derives from Type, initializes common state through Type, implements required-side dispatch, and removes duplicated common state
- [X] T007 [P] Update src/types/primitive_type.cppm to retain the PrimitiveType intermediate marker and derive it through DataType without adding state
- [X] T008 [P] Update src/types/composite_type.cppm to retain the CompositeType intermediate marker and derive it through DataType without adding state
- [X] T009 Remove obsolete variant-based construction and content dispatch references from src/types/type.cppm and src/types/type.cpp while preserving all Phase 2 public behavior
- [X] T010 Configure and build the windows-debug target using the CMake configuration in CMakePresets.json after the hierarchy refactor, resolving module dependency errors in src/types/type.cppm, src/types/data_type.cppm, and src/types/data_type_category.cppm

**Checkpoint**: Type, DataType, PrimitiveType, CompositeType, and DataTypeCategory form the planned hierarchy with one common description cache.

---

## Phase 3: User Story 1 - Work with the concrete kind a factory creates (Priority: P1) MVP

**Goal**: Every concrete factory and predefined accessor returns its exact immutable concrete shared handle while preserving all common behavior.

**Independent Test**: Compile and run the concrete factory/predefined assertions, hierarchy checks, and description-cache tests; every creation result exposes concrete operations without conversion and still binds to std::shared_ptr<const Type>.

### Tests for User Story 1

- [X] T011 [P] [US1] Add compile-time and runtime inheritance assertions for all concrete primitive, composite, and category classes in tests/unit/type_hierarchy_tests.cpp
- [X] T012 [P] [US1] Add static return-type assertions and concrete-property access checks for all factories in tests/unit/factory_result_tests.cpp
- [X] T013 [P] [US1] Add concrete return-type and preserved identity, level, description, and compatibility assertions for all predefined accessors in tests/unit/predefined_types_tests.cpp
- [X] T014 [P] [US1] Add repeated and concurrent first-description tests for primitive, composite, and category instances in tests/unit/description_cache_tests.cpp
- [X] T015 [US1] Adapt the existing identity and level assertions for direct concrete handles while preserving Phase 2 expectations in tests/unit/type_identity_tests.cpp and tests/unit/type_level_tests.cpp

### Implementation for User Story 1

- [X] T016 [P] [US1] Update the IntegerType declaration and factory to return std::shared_ptr<const IntegerType> and construct directly with std::make_shared in src/types/primitive_types/integer_type.cppm and src/types/primitive_types/integer_type.cpp
- [X] T017 [P] [US1] Update the FloatType declaration and factory to return std::shared_ptr<const FloatType> and construct directly with std::make_shared in src/types/primitive_types/float_type.cppm and src/types/primitive_types/float_type.cpp
- [X] T018 [P] [US1] Update the BooleanType declaration and factory to return std::shared_ptr<const BooleanType> and construct directly with std::make_shared in src/types/primitive_types/boolean_type.cppm and src/types/primitive_types/boolean_type.cpp
- [X] T019 [P] [US1] Update the DecimalType declaration and factory to return std::shared_ptr<const DecimalType> and construct directly with std::make_shared in src/types/primitive_types/decimal_type.cppm and src/types/primitive_types/decimal_type.cpp
- [X] T020 [P] [US1] Update the StringType declaration and factory to return std::shared_ptr<const StringType> and construct directly with std::make_shared in src/types/primitive_types/string_type.cppm and src/types/primitive_types/string_type.cpp
- [X] T021 [P] [US1] Update the DateType declaration and factory to return std::shared_ptr<const DateType> and construct directly with std::make_shared in src/types/primitive_types/date_type.cppm and src/types/primitive_types/date_type.cpp
- [X] T022 [P] [US1] Update the TimeType declaration and factory to return std::shared_ptr<const TimeType> and construct directly with std::make_shared in src/types/primitive_types/time_type.cppm and src/types/primitive_types/time_type.cpp
- [X] T023 [P] [US1] Update the DateTimeType declaration and factory to return std::shared_ptr<const DateTimeType> and construct directly with std::make_shared in src/types/primitive_types/date_time_type.cppm and src/types/primitive_types/date_time_type.cpp
- [X] T024 [P] [US1] Update the DurationType declaration and factory to return std::shared_ptr<const DurationType> and construct directly with std::make_shared in src/types/primitive_types/duration_type.cppm and src/types/primitive_types/duration_type.cpp
- [X] T025 [P] [US1] Update the ListType declaration and factory to return std::shared_ptr<const ListType> and construct directly with std::make_shared in src/types/composite_types/list_type.cppm and src/types/composite_types/list_type.cpp
- [X] T026 [P] [US1] Update the SetType declaration and factory to return std::shared_ptr<const SetType> and construct directly with std::make_shared in src/types/composite_types/set_type.cppm and src/types/composite_types/set_type.cpp
- [X] T027 [P] [US1] Update the MapType declaration and factory to return std::shared_ptr<const MapType> and construct directly with std::make_shared in src/types/composite_types/map_type.cppm and src/types/composite_types/map_type.cpp
- [X] T028 [P] [US1] Update the SequenceType declaration and factory to return std::shared_ptr<const SequenceType> and construct directly with std::make_shared in src/types/composite_types/sequence_type.cppm and src/types/composite_types/sequence_type.cpp
- [X] T029 [P] [US1] Update the NumericCategory declaration and factory to return std::shared_ptr<const NumericCategory> and construct directly with std::make_shared in src/types/categories/numeric_category.cppm and src/types/categories/numeric_category.cpp
- [X] T030 [P] [US1] Update the CollectionCategory declaration and factory to return std::shared_ptr<const CollectionCategory> and construct directly with std::make_shared in src/types/categories/collection_category.cppm and src/types/categories/collection_category.cpp
- [X] T031 [P] [US1] Update the SequenceableCategory declaration and factory to return std::shared_ptr<const SequenceableCategory> and construct directly with std::make_shared in src/types/categories/sequenceable_category.cppm and src/types/categories/sequenceable_category.cpp
- [X] T032 [US1] Update nested element, key, and value declarations to retain std::shared_ptr<const Type> while accepting concrete shared results in src/types/composite_types/list_type.cppm, src/types/composite_types/set_type.cppm, src/types/composite_types/map_type.cppm, and src/types/composite_types/sequence_type.cppm
- [X] T033 [US1] Change every predefined and prebuilt accessor to return its concrete shared pointee while preserving existing instances and identities in src/types/primitive_types/*.cppm, src/types/primitive_types/*.cpp, src/types/composite_types/*.cppm, src/types/composite_types/*.cpp, src/types/categories/*.cppm, and src/types/categories/*.cpp
- [X] T034 [US1] Update existing primitive behavior call sites for concrete factory handles in tests/unit/boolean_type_tests.cpp, tests/unit/integer_type_tests.cpp, tests/unit/float_type_tests.cpp, tests/unit/decimal_type_tests.cpp, tests/unit/string_type_tests.cpp, tests/unit/date_type_tests.cpp, tests/unit/time_type_tests.cpp, tests/unit/date_time_type_tests.cpp, and tests/unit/duration_type_tests.cpp
- [X] T035 [US1] Update existing composite and category behavior call sites for concrete factory handles in tests/unit/list_type_tests.cpp, tests/unit/set_type_tests.cpp, tests/unit/map_type_tests.cpp, tests/unit/sequence_type_tests.cpp, tests/unit/category_tests.cpp, and tests/unit/compatibility_tests.cpp

**Checkpoint**: US1 compiles with zero-conversion concrete factory and predefined handles, all 16 concrete kinds preserve Phase 2 behavior, and each object uses one common cache.

---

## Phase 4: User Story 2 - Narrow a general type to its specific kind (Priority: P2)

**Goal**: A Type handle narrows safely to concrete and intermediate descendants and returns an independently retained shared handle.

**Independent Test**: Run the narrowing suite against all 16 concrete kinds, all four intermediate abstractions, cross-branch mismatches, exact diagnostics, and original-handle release.

### Tests for User Story 2

- [X] T036 [P] [US2] Replace reference-shape narrowing assertions with std::shared_ptr<const T> assertions for every concrete kind in tests/unit/type_as_tests.cpp
- [X] T037 [P] [US2] Add valid narrowing tests for DataType, PrimitiveType, CompositeType, and DataTypeCategory in tests/unit/type_as_tests.cpp
- [X] T038 [P] [US2] Add shared-owner lifetime and exact mismatch-diagnostic tests, including "Type object's type is [actual], not [requested].", in tests/unit/type_as_tests.cpp

### Implementation for User Story 2

- [X] T039 [US2] Add the constrained Type::as<T>() declaration and dynamic-cast implementation in src/types/type.cppm to return std::shared_ptr<const T> for any Type descendant
- [X] T040 [US2] Add stable requested-kind names for DataType, PrimitiveType, CompositeType, and DataTypeCategory and exact mismatch construction for intermediate targets in src/types/type.cppm and src/types/type.cpp
- [X] T041 [US2] Derive Type from std::enable_shared_from_this<Type> and return an aliasing shared_ptr that retains the original owner in src/types/type.cppm and src/types/type.cpp
- [X] T042 [US2] Replace remaining reference-based as<T>() usage with shared-handle usage in tests/unit/type_as_tests.cpp and tests/unit/compatibility_tests.cpp

**Checkpoint**: US2 supports all concrete and intermediate narrowing, preserves exact both-kinds diagnostics, and keeps narrowed objects alive after all peer handles are released.

---

## Phase 5: User Story 3 - Discover the correct accessor for an access-level data type (Priority: P3)

**Goal**: Each Access-level data type exposes its fixed accessor identifier, while Compare-level data types and every category expose none.

**Independent Test**: Run the accessor matrix for all 15 identifiers, property-sensitive String and Duration variants, Compare-level data types, and categories; every result matches the contract.

### Tests for User Story 3

- [X] T043 [P] [US3] Add the complete 15-member AccessorId enumeration and display-name assertions in tests/unit/accessor_id_tests.cpp
- [X] T044 [P] [US3] Add Access-level mapping cases for Boolean, Integer, Float, Decimal, Byte/UTF-8 String, Date, Time, DateTime, Duration groups, List, Set, Map, and Sequence in tests/unit/accessor_id_tests.cpp
- [X] T045 [P] [US3] Add absence cases for Compare-level primitive/composite data types and all categories in tests/unit/accessor_id_tests.cpp

### Implementation for User Story 3

- [X] T046 [P] [US3] Create src/types/accessor_id.cppm with the fixed 15-member AccessorId enum class and accessor identifier display-name declaration: Boolean, Integer, Float, Decimal, ByteString, Utf8String, Date, Time, DateTime, YearToMonthDuration, DayToSecondDuration, List, Set, Map, Sequence
- [X] T047 [P] [US3] Create src/types/accessor_id.cpp with the complete AccessorId display-name mapping and explicit invalid-value handling
- [X] T048 [US3] Add immutable std::optional<AccessorId> storage and the accessor_id() query to src/types/type.cppm, initialized from a constructor argument in src/types/type.cppm and src/types/type.cpp
- [X] T049 [P] [US3] Pass Boolean, Integer, Float, and Decimal access identifiers once from their concrete constructors when the computed level is TypeLevel::Access in src/types/primitive_types/boolean_type.cpp, src/types/primitive_types/integer_type.cpp, src/types/primitive_types/float_type.cpp, and src/types/primitive_types/decimal_type.cpp
- [X] T050 [P] [US3] Pass ByteString or Utf8String based on the encoding property after level calculation in src/types/primitive_types/string_type.cpp
- [X] T051 [P] [US3] Pass Date, Time, and DateTime access identifiers once from their concrete constructors when the computed level is TypeLevel::Access in src/types/primitive_types/date_type.cpp, src/types/primitive_types/time_type.cpp, and src/types/primitive_types/date_time_type.cpp
- [X] T052 [P] [US3] Pass YearToMonthDuration or DayToSecondDuration based on the unit group after level calculation in src/types/primitive_types/duration_type.cpp
- [X] T053 [P] [US3] Pass List, Set, Map, and Sequence access identifiers once from their concrete constructors when the computed level is TypeLevel::Access in src/types/composite_types/list_type.cpp, src/types/composite_types/set_type.cpp, src/types/composite_types/map_type.cpp, and src/types/composite_types/sequence_type.cpp
- [X] T054 [P] [US3] Initialize all category accessor identifiers to std::nullopt in src/types/categories/numeric_category.cpp, src/types/categories/collection_category.cpp, and src/types/categories/sequenceable_category.cpp
- [X] T055 [US3] Ensure every Compare-level data type passes std::nullopt and that no constructor recomputes an accessor identifier outside construction in src/types/primitive_types/*.cpp and src/types/composite_types/*.cpp

**Checkpoint**: US3 reports exactly the specified immutable accessor identifier for every Access-level type and none for every Compare-level type or category.

---

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: Complete mechanical adaptation, regression validation, and contract cleanup across all stories.

- [X] T056 [P] Update remaining Phase 2 handle-shape assertions without changing semantic expectations in tests/unit/values_comparable_tests.cpp, tests/unit/category_tests.cpp, and tests/unit/compatibility_tests.cpp
- [X] T057 [P] Remove specification-reference text from public API Doxygen comments and preserve concise non-repeating comments in src/types/type.cppm, src/types/data_type.cppm, src/types/data_type_category.cppm, and src/types/accessor_id.cppm
- [X] T058 Run the focused hierarchy, factory, narrowing, accessor-ID, and cache scenarios documented in specs/004-phase3-type-refinements/quickstart.md and correct failures in the corresponding src/types/ and tests/unit/ files
- [X] T059 Run the full CTest suite through the windows-debug preset documented in specs/004-phase3-type-refinements/quickstart.md and verify all Phase 2 regression tests pass unchanged

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies and can start immediately.
- **Foundational (Phase 2)**: Depends on Setup and blocks every user story.
- **User Story 1 (Phase 3)**: Depends on Foundational completion; delivers the MVP.
- **User Story 2 (Phase 4)**: Depends on the common Type hierarchy and concrete ownership from US1.
- **User Story 3 (Phase 5)**: Depends on the concrete constructors and common Type state from US1.
- **Polish (Phase 6)**: Depends on all desired user stories.

### User Story Completion Order

```text
Setup
  -> Foundational
      -> US1 (P1, MVP)
          -> US2 (P2)
          -> US3 (P3)
              -> Polish
```

US2 and US3 may proceed in parallel after US1 if the team coordinates separate changes to src/types/type.cppm and concrete constructor files.

### Parallel Opportunities

- T007 and T008 can update the independent intermediate modules in parallel.
- T011-T014 can add the four US1 test files in parallel.
- T016-T031 can update different concrete modules and their factories in parallel after the foundational hierarchy compiles.
- T036-T038 can extend independent sections of the narrowing test file, but should be coordinated as a single file edit to avoid conflicts.
- T043-T045 can extend independent sections of the accessor test file, but should be coordinated as a single file edit to avoid conflicts.
- T046 and T047 can create the accessor module interface and implementation in parallel.
- T049-T054 can update independent concrete implementation units in parallel after T048 establishes common accessor state.
- T056 and T057 can run in parallel during Polish.

## Parallel Example: User Story 1

```text
Parallel batch A:
T016 IntegerType concrete handle
T017 FloatType concrete handle
T018 BooleanType concrete handle
T019 DecimalType concrete handle

Parallel batch B:
T025 ListType concrete handle
T026 SetType concrete handle
T027 MapType concrete handle
T028 SequenceType concrete handle
```

## Parallel Example: User Story 2

```text
After T039 establishes the shared as<T>() signature:
T040 intermediate requested names
T041 aliasing owner behavior
```

## Parallel Example: User Story 3

```text
After T048 establishes Type::accessor_id():
T049 primitive fixed mappings
T050 String property-sensitive mapping
T052 Duration property-sensitive mapping
T053 composite fixed mappings
T054 category absence mapping
```

## Implementation Strategy

### MVP First (User Story 1 Only)

1. Complete Phase 1: Setup.
2. Complete Phase 2: Foundational hierarchy and cache ownership.
3. Complete Phase 3: User Story 1.
4. Stop and validate concrete handle types, implicit base conversion, cache reuse, and all Phase 2 regressions.
5. Deliver or demonstrate the concrete-handle API before adding narrowing and accessor IDs.

### Incremental Delivery

1. Setup + Foundational establish one polymorphic Type root.
2. US1 exposes concrete factory and predefined handles and preserves existing behavior.
3. US2 adds shareable checked narrowing to concrete and intermediate levels.
4. US3 adds immutable AccessorId selection for Access-level types.
5. Polish completes the full quickstart and CTest validation.

### Task Count Summary

- Phase 1: 2 tasks
- Phase 2: 8 tasks
- US1: 25 tasks
- US2: 7 tasks
- US3: 13 tasks
- Polish: 4 tasks
- Total: 59 tasks


