---
description: "Implementation tasks for the Phase 1 Data Type System"
---

# Tasks: Phase 1 Data Type System

**Input**: Design documents from `specs/001-phase1-type-system/`

**Prerequisites**: `plan.md`, `spec.md`, `research.md`, `data-model.md`, `contracts/type-system-api.md`

**Tests**: Required by the specification's acceptance scenarios and success criteria. Add Google Test cases registered with CTest for construction, validation, type levels, compatibility, explanations, nested types, categories, and immutability.

**Organization**: Tasks are grouped by user story so each story can be implemented and evaluated as an incremental deliverable.

## Format: `[ID] [P?] [Story?] Description`

- **[P]**: The task can run in parallel with other marked tasks because it targets a separate file and has no incomplete prerequisites.
- **[Story]**: User-story label, required only for tasks in user-story phases.
- Include the exact file path in every task.

## Phase 1: Setup

**Purpose**: Establish the C++23 named-module library build, test infrastructure, and documented generator presets.

- [ ] T001 Configure `CMakeLists.txt` for CMake 3.28+, C++23 with extensions disabled, the library module target using `.cppm` sources and `FILE_SET CXX_MODULES`, module-aware generators, and CTest.
- [ ] T002 [P] Add Ninja configure/build/test presets and a Windows Visual Studio generator configure preset in `CMakePresets.json`.
- [ ] T003 Add the Google Test dependency pinned through FetchContent, test executable, `GTest::gtest_main` linkage, `gtest_discover_tests`, and CTest integration in `tests/CMakeLists.txt`.

## Phase 2: Foundational

**Purpose**: Define shared type identities, levels, and property value types required by every story.

- [ ] T004 Export the shared `Type` interface, `TypeIdentity` values in the required order (`Integer`, `Float`, `String`, `List`, `Sequence`, `Numeric`, `Collection`, `Sequenceable`), and `Access`/`Compare` levels in `src/type/Type.cppm`.
- [ ] T005 [P] Define immutable shared encoding, storage-strategy, storage-value, and property types in `src/type/properties/TypeProperties.cppm`.

**Checkpoint**: The named-module library and CTest structure are configured, and the shared type and property model is available to user stories.

## Phase 3: User Story 1 - Describe Data Types (Priority: P1)

**Goal**: Describe all five concrete types with validated read-only properties and correct type levels.

**Independent Test**: Construct Integer, Float, String, List, and Sequence descriptions; inspect identity, properties, and Access/Compare level; verify invalid combinations produce the specified validation errors; and establish that properties are immutable after construction.

### Tests for User Story 1

- [ ] T006 [US1] Add Google Test cases for all five concrete type identities, supported and unsupported property values, Access/Compare criteria, exact UTF-8 Fixed Size and List-with-storage validation messages, and read-only properties in `tests/unit/type_description_tests.cpp`.

### Implementation for User Story 1

- [ ] T007 [P] [US1] Implement signed/unsigned encoding, 8/16/32/64-bit storage, validation, Access only when both properties are specified, and read-only accessors in `src/type/primitive/IntegerType.cppm`.
- [ ] T008 [P] [US1] Implement 32/64-bit storage, validation, Access only when storage is specified, and read-only accessors in `src/type/primitive/FloatType.cppm`.
- [ ] T009 [P] [US1] Implement Byte/Utf8 encoding and Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size storage; require numeric values for the first three, reject a value for Variable Size, reject Utf8 with Fixed Size using `Fixed-sized storage is unavailable for UTF-8 strings.`, measure values in encoded bytes, and set Access only when encoding and storage are specified in `src/type/primitive/StringType.cppm`.
- [ ] T010 [P] [US1] Implement an optional element type and Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size storage; require numeric values for the first three, reject a value for Variable Size, require an element type when storage is specified using `List storage is specified, but not value type.`, set Access only when storage and an Access-level element type are specified, and expose read-only properties in `src/type/composite/ListType.cppm`.
- [ ] T011 [P] [US1] Implement the optional element type, Access only when the element type is Access, Compare otherwise, and read-only accessors in `src/type/composite/SequenceType.cppm`.

**Checkpoint**: All five concrete type descriptions satisfy their construction, validation, type-level, and immutability requirements independently.

## Phase 4: User Story 2 - Compare Required and Provided Types (Priority: P1)

**Goal**: Compare concrete types by required properties and report deterministic, actionable incompatibility explanations.

**Independent Test**: Exercise matching and mismatching primitive/composite types; omitted and missing required properties; integer/float width ordering; exact string/list storage matching; recursive element comparisons; and explanations identifying both types and the incompatible rule.

### Tests for User Story 2

- [ ] T012 [US2] Add Google Test cases for concrete compatibility, omitted versus missing required properties, integer and float width direction, string/list exact property matching, recursive List/Sequence comparisons, and deterministic explanations in `tests/unit/compatibility_tests.cpp`.

### Implementation for User Story 2

- [ ] T013 [US2] Implement the boolean compatibility operation and deterministic incompatibility explanations for concrete types in `src/type/compatibility.cppm`: omitted required properties impose no constraint; required properties must exist in the provided type; integer encodings match and required width is at least the provided width; required Float width is at least provided width; String properties match exactly; List storage strategy/value match and element types compare recursively; Sequence element types compare recursively; different concrete identities are incompatible; explanations name both descriptions and the responsible property or rule.

**Checkpoint**: Concrete compatibility and explanations satisfy the API contract independently of category behavior.

## Phase 5: User Story 3 - Compare Types by Category (Priority: P2)

**Goal**: Describe Numeric, Collection, and Sequenceable categories and compare concrete types or categories against category requirements.

**Independent Test**: Check category identities and Compare levels; all category memberships and category-subset directions; category-to-concrete incompatibility; and recursive optional element-type comparisons for Collection and Sequenceable.

### Tests for User Story 3

- [ ] T014 [US3] Add Google Test cases for category identity and Compare level, concrete membership, both category-subset directions, category-versus-concrete incompatibility, and recursive category element requirements in `tests/unit/category_compatibility_tests.cpp`.

### Implementation for User Story 3

- [ ] T015 [P] [US3] Implement the immutable Numeric category with Integer and Float membership and Compare level in `src/type/category/NumericCategory.cppm`.
- [ ] T016 [P] [US3] Implement the immutable Collection category with List membership, an optional element type, and Compare level in `src/type/category/CollectionCategory.cppm`.
- [ ] T017 [P] [US3] Implement the immutable Sequenceable category with List and Sequence membership, an optional element type, and Compare level in `src/type/category/SequenceableCategory.cppm`.
- [ ] T018 [US3] Extend compatibility and deterministic explanations in `src/type/compatibility.cppm` for concrete-to-category membership, category subset checks, same-category rules, and recursive element comparisons when both categories specify element types.

**Checkpoint**: Category membership and compatibility satisfy the specification alongside concrete compatibility.

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: Document the public module API and validate the documented toolchain workflow.

- [ ] T019 Add Doxygen documentation for exported types, property constraints, validation failures, Type Levels, and compatibility operations in `src/type/Type.cppm`, `src/type/properties/TypeProperties.cppm`, `src/type/primitive/IntegerType.cppm`, `src/type/primitive/FloatType.cppm`, `src/type/primitive/StringType.cppm`, `src/type/composite/ListType.cppm`, `src/type/composite/SequenceType.cppm`, `src/type/category/NumericCategory.cppm`, `src/type/category/CollectionCategory.cppm`, `src/type/category/SequenceableCategory.cppm`, and `src/type/compatibility.cppm`.
- [ ] T020 Run the configure, build, and CTest commands documented in `specs/001-phase1-type-system/quickstart.md` with a supported module-aware toolchain, then record the actual VS Code IntelliSense result and any limitation in `specs/001-phase1-type-system/quickstart.md`.

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: T001 and T002 establish the root build and presets; T003 depends on the root CMake project structure from T001.
- **Foundational (Phase 2)**: Depends on Setup; both shared modules must be available before user-story implementation.
- **User Story 1 (Phase 3)**: Depends on Foundational; no dependency on another user story.
- **User Story 2 (Phase 4)**: Depends on User Story 1 concrete descriptions.
- **User Story 3 (Phase 5)**: Depends on User Story 1 descriptions and User Story 2 compatibility operations.
- **Polish (Phase 6)**: Depends on all three user stories.

### User Story Dependencies

- **US1 (P1)**: Starts after the Foundational phase and is the independent type-description MVP.
- **US2 (P1)**: Starts after US1 because concrete descriptions are its comparison inputs.
- **US3 (P2)**: Starts after US1 and US2 because it extends concrete compatibility with category rules.

### Within Each User Story

- Add each story's tests before its implementation tasks so the expected behavior is defined first.
- Complete all concrete-type implementations before beginning concrete compatibility.
- Complete category implementations before extending compatibility with category rules.

### Parallel Opportunities

- T002 can run alongside T001 because presets are a separate file.
- T005 can run alongside T004 because shared property value types are in a separate module.
- After T006, T007–T011 can proceed in parallel because each implements a distinct concrete type module.
- After T012, T013 is the sole concrete compatibility implementation task.
- After T014, T015–T017 can proceed in parallel because each implements a distinct category module.
- Complete T018 after T013 and T015–T017; T019 and T020 follow all user-story work.

## Implementation Strategy

### MVP First (User Story 1)

Complete Setup and Foundational phases, then deliver the five validated concrete type descriptions with their identity, properties, Type Levels, exact validation errors, and immutability behavior.

### Incremental Delivery

1. Deliver and evaluate US1 as the type-description MVP.
2. Add US2 concrete compatibility and deterministic explanations.
3. Add US3 category descriptions, memberships, and category compatibility.
4. Complete Doxygen documentation and validate the documented build/test and VS Code workflow.
