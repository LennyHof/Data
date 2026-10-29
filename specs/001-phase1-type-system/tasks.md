---
description: "Implementation tasks for the Phase 1 Data Type System"
---

# Tasks: Phase 1 Data Type System

**Input**: Design documents from `specs/001-phase1-type-system/`

**Prerequisites**: `plan.md`, `spec.md`, `research.md`, `data-model.md`, `contracts/type-system-api.md`

**Tests**: Included because the specification requires CTest coverage for construction, validation, type levels, compatibility, explanations, nested types, and immutability.

**Organization**: Tasks are grouped by user story so each story can be implemented and verified as an incremental deliverable.

## Phase 1: Setup

**Purpose**: Establish the C++23 named-module build and test project structure.

- [ ] T001 Configure the root CMake project for C++23, CMake 3.28+, module-aware generators, and the planned library module layout in `CMakeLists.txt`
- [ ] T002 [P] Add VS Code-friendly Ninja configure/build/test presets and a Windows Visual Studio generator configure preset in `CMakePresets.json`
- [ ] T003 Add the CTest unit-test executable and registration in `tests/CMakeLists.txt`

---

## Phase 2: Foundational

**Purpose**: Define shared type identities, levels, and property value types required by every story.

- [ ] T004 Export the shared `Type` interface, ordered identities (`Integer`, `Float`, `String`, `List`, `Sequence`, `Numeric`, `Collection`, `Sequenceable`), and `Access`/`Compare` levels in `src/type/Type.cppm`
- [ ] T005 [P] Define immutable shared encoding, storage-strategy, storage-value, and property types in `src/type/properties/TypeProperties.cppm`

**Checkpoint**: The shared type model and CTest project structure are ready for story implementation.

---

## Phase 3: User Story 1 - Describe Data Types (Priority: P1)

**Goal**: Describe all five concrete types with validated, read-only properties and correct type levels.

**Independent Test**: Construct Integer, Float, String, List, and Sequence descriptions; verify their identities, properties, Access/Compare levels, exact validation errors, and immutability.

### Tests for User Story 1

- [ ] T006 [US1] Add CTest unit cases for concrete type construction, type levels, invalid UTF-8 fixed-size strings and lists missing element types, and property immutability in `tests/unit/type_description_tests.cpp`

### Implementation for User Story 1

- [ ] T007 [P] [US1] Implement Integer type properties with `"signed/unsigned"` encoding and `"8-, 16-, 32-, or 64-bit storage"`, `"Reject unsupported encodings or widths."`, Access only when both properties are specified, and read-only accessors in `src/type/primitive/IntegerType.cppm`
- [ ] T008 [P] [US1] Implement Float type properties with `"32- or 64-bit storage"`, `"Reject unsupported widths."`, Access only when storage is specified, and read-only accessors in `src/type/primitive/FloatType.cppm`
- [ ] T009 [P] [US1] Implement Byte/Utf8 encodings and Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size storage; require numeric values for the first three and no value for Variable Size; enforce `"Utf8 cannot use Fixed Size."` and `"Sizes/capacities use encoded bytes."`; set Access only when encoding and storage are specified in `src/type/primitive/StringType.cppm`
- [ ] T010 [P] [US1] Implement List element and Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size storage properties; require numeric values for the first three and no value for Variable Size; enforce `"Storage requires an element type."` and exact error `"List storage is specified, but not value type."`; set Access only when storage is specified and the element type is Access in `src/type/composite/ListType.cppm`
- [ ] T011 [P] [US1] Implement Sequence element properties, Access/Compare level, and read-only accessors in `src/type/composite/SequenceType.cppm`

**Checkpoint**: All five concrete type descriptions pass the User Story 1 tests independently.

---

## Phase 4: User Story 2 - Compare Required and Provided Types (Priority: P1)

**Goal**: Compare concrete types by required properties and report deterministic, actionable incompatibility explanations.

**Independent Test**: Exercise matching and mismatching primitive/composite types, omitted and missing required properties, width ordering, nested element types, and explanation content.

### Tests for User Story 2

- [ ] T012 [US2] Add CTest unit cases for concrete compatibility rules, recursive List/Sequence comparisons, and deterministic explanations naming both types and the incompatible property in `tests/unit/compatibility_tests.cpp`

### Implementation for User Story 2

- [ ] T013 [US2] Implement boolean compatibility and deterministic explanations in `src/type/compatibility.cppm`: required omitted properties impose no constraint; required properties must exist in the provided type; integer encodings match and required width is at least the provided width; required Float width is at least provided width; String properties match exactly; List storage matches exactly and element types compare recursively; Sequence element types compare recursively; different concrete identities are incompatible; explanations name both descriptions and the responsible rule

**Checkpoint**: Concrete compatibility checks and explanations pass independently using the descriptions from User Story 1.

---

## Phase 5: User Story 3 - Compare Types by Category (Priority: P2)

**Goal**: Describe Numeric, Collection, and Sequenceable categories and compare concrete types or categories against category requirements.

**Independent Test**: Verify category identities and Compare levels, every defined membership and category-subset result, category/concrete incompatibility, and recursive category element-type comparisons.

### Tests for User Story 3

- [ ] T014 [US3] Add CTest unit cases for category identity and level, membership, category subset compatibility, concrete/category mismatches, and recursive element requirements in `tests/unit/category_compatibility_tests.cpp`

### Implementation for User Story 3

- [ ] T015 [P] [US3] Implement Numeric category membership and immutable category description in `src/type/category/NumericCategory.cppm`
- [ ] T016 [P] [US3] Implement Collection category membership, optional element type, and immutable category description in `src/type/category/CollectionCategory.cppm`
- [ ] T017 [P] [US3] Implement Sequenceable category membership, optional element type, and immutable category description in `src/type/category/SequenceableCategory.cppm`
- [ ] T018 [US3] Extend compatibility and deterministic explanations for concrete-to-category membership, category subset checks, and recursive category element requirements in `src/type/compatibility.cppm`

**Checkpoint**: All category membership and comparison rules pass independently alongside concrete compatibility.

---

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: Complete public API documentation and verify the documented toolchain workflow.

- [ ] T019 Add Doxygen documentation for exported types, properties, validation behavior, and compatibility operations in `src/type/Type.cppm`, `src/type/properties/TypeProperties.cppm`, `src/type/primitive/IntegerType.cppm`, `src/type/primitive/FloatType.cppm`, `src/type/primitive/StringType.cppm`, `src/type/composite/ListType.cppm`, `src/type/composite/SequenceType.cppm`, `src/type/category/NumericCategory.cppm`, `src/type/category/CollectionCategory.cppm`, `src/type/category/SequenceableCategory.cppm`, and `src/type/compatibility.cppm`
- [ ] T020 Run the configure, build, and CTest commands in `specs/001-phase1-type-system/quickstart.md` with a supported module-aware toolchain and record the actual VS Code IntelliSense result in `specs/001-phase1-type-system/quickstart.md`

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies; establish the build and CTest structure first.
- **Foundational (Phase 2)**: Depends on Setup; blocks all user stories.
- **User Story 1 (Phase 3)**: Depends on Foundational; no dependency on another story.
- **User Story 2 (Phase 4)**: Depends on User Story 1 concrete descriptions.
- **User Story 3 (Phase 5)**: Depends on User Story 1 descriptions and User Story 2's compatibility operation.
- **Polish (Phase 6)**: Depends on all three user stories.

### User Story Dependencies

- **US1 (P1)**: Starts after the Foundational phase; independent MVP.
- **US2 (P1)**: Starts after US1 because concrete descriptions are its comparison inputs.
- **US3 (P2)**: Starts after US1 and US2 because it extends the compatibility operation with category rules.

### Parallel Opportunities

- T002 can run alongside T001; T003 follows T001 because it is included by the root CMake project.
- T004 and T005 can be implemented in parallel after Setup.
- Within US1, T007–T011 target separate module files and can be implemented in parallel after T006.
- Within US3, T015–T017 target separate category module files and can be implemented in parallel after T014; T018 follows those category implementations.
- User story phases are dependency-ordered and are not parallelizable as a whole.

## Parallel Example: User Story 1

```text
After T006, implement these separate module files in parallel:
T007 IntegerType.cppm
T008 FloatType.cppm
T009 StringType.cppm
T010 ListType.cppm
T011 SequenceType.cppm
```

## Parallel Example: User Story 2

```text
T012 defines compatibility behavior in its own test file; complete it before T013.
T013 is the sole implementation task for compatibility.cppm, so no US2 implementation tasks run concurrently.
```

## Parallel Example: User Story 3

```text
After T014, implement these separate category modules in parallel:
T015 NumericCategory.cppm
T016 CollectionCategory.cppm
T017 SequenceableCategory.cppm
Then complete T018 to connect category comparisons to compatibility.cppm.
```

## Implementation Strategy

### MVP First (User Story 1)

1. Complete Setup and Foundational phases.
2. Complete US1 tests and concrete type implementations.
3. Stop and validate all five concrete descriptions, their levels, validation behavior, and immutability.

### Incremental Delivery

1. Deliver US1 as the type-description MVP.
2. Add US2 concrete compatibility and explanations; validate it independently.
3. Add US3 categories and category compatibility; validate memberships, subset rules, and nested requirements.
4. Complete Doxygen documentation and quickstart/tooling verification.

## Notes

- Task IDs are sequential; `[P]` appears only where tasks target independent files with no unfinished prerequisites.
- Tests are scheduled before their story implementations so expected behavior can be checked against the specification.
- Do not use `import std`; include standard-library headers in global module fragments or implementation units as required by the implementation plan.
- Keep runtime values, storage allocation, schemas, and variable initialization out of this phase.
