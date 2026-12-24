---

description: "Task list for provider-backed byte and UTF-8 string accessors"
---

# Tasks: Provider String Accessors

**Input**: Design documents from `/specs/007-provider-string-accessors/`

**Prerequisites**: plan.md (required), spec.md (required for user stories), research.md, data-model.md, contracts/public-api.md, quickstart.md

**Tests**: Required by the specification, quickstart validation scenarios, and the project constitution.

**Organization**: Tasks are grouped by user story to preserve independent implementation and validation checkpoints.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependency on incomplete work)
- **[Story]**: User story label: `[US1]`, `[US2]`, `[US3]`, or `[US4]`
- Every task includes an exact repository file path

## Path Conventions

- Source modules: `src/`
- Unit tests: `tests/unit/`
- Build definitions: `src/CMakeLists.txt` and `tests/CMakeLists.txt`
- Feature validation: `specs/007-provider-string-accessors/quickstart.md`

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Register the planned modules and tests with the existing CMake targets.

- [X] T001 Add `src/provider/provider.cppm`, `src/provider/default_provider.cppm`, `src/provider/default_provider.cpp`, `src/provider/adaptors/primitive_adaptors/byte_string_adaptor.cppm`, `src/provider/adaptors/primitive_adaptors/utf8_string_adaptor.cppm`, `src/provider/default_provider_adaptors/default_byte_string_adaptor.cppm`, `src/provider/default_provider_adaptors/default_byte_string_adaptor.cpp`, `src/provider/default_provider_adaptors/default_utf8_string_adaptor.cppm`, `src/provider/default_provider_adaptors/default_utf8_string_adaptor.cpp`, `src/values/primitives/byte_string.cppm`, `src/values/primitives/byte_string.cpp`, `src/values/primitives/utf8_string.cppm`, and `src/values/primitives/utf8_string.cpp` to the appropriate CXX module or private source file sets in `src/CMakeLists.txt`
- [X] T002 Add `tests/unit/provider_tests.cpp`, `tests/unit/default_provider_tests.cpp`, `tests/unit/byte_string_accessor_tests.cpp`, and `tests/unit/utf8_string_accessor_tests.cpp` to `data_library_tests` in `tests/CMakeLists.txt`

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Provide the shared provider contracts, stateless default provider, and temporary stores required by all string stories.

**CRITICAL**: No user story can be completed until this phase finishes.

- [X] T003 [P] Define the exported `ByteStringAdaptor` abstract class with exact-type `set(const StringType&, std::string_view)` and `get(const StringType&) const` operations and Doxygen borrowed-view ownership documentation in `src/provider/adaptors/primitive_adaptors/byte_string_adaptor.cppm`
- [X] T004 [P] Define the exported `Utf8StringAdaptor` abstract class with exact-type `set(const StringType&, std::u8string_view)` and `get(const StringType&) const` operations and Doxygen borrowed-view ownership documentation in `src/provider/adaptors/primitive_adaptors/utf8_string_adaptor.cppm`
- [X] T005 Define the exported abstract `Provider` factory with `make_byte_string` and `make_utf8_string` returning exclusive `std::unique_ptr` ownership and import both adaptor contracts in `src/provider/provider.cppm` (depends on T003 and T004)
- [X] T006 [P] Define the exported `DefaultByteStringAdaptor` class with exclusive `std::string` temporary storage and constructor ownership of the exact `StringType` in `src/provider/default_provider_adaptors/default_byte_string_adaptor.cppm`
- [X] T007 [P] Define the exported `DefaultUtf8StringAdaptor` class with exclusive `std::u8string` temporary storage and constructor ownership of the exact `StringType` in `src/provider/default_provider_adaptors/default_utf8_string_adaptor.cppm`
- [X] T008 Implement byte temporary-store initialization so Fixed Size performs `resize(n)`, Fixed Capacity and Initial Capacity perform `reserve(n)`, and Variable Size starts empty, while every `get` and `set` preserves exact bytes and replaces content without transformation or truncation in `src/provider/default_provider_adaptors/default_byte_string_adaptor.cpp`
- [X] T009 Implement UTF-8 temporary-store initialization so Fixed Capacity and Initial Capacity perform `reserve(n)` and Variable Size starts empty, while every `get` and `set` preserves exact code units without validation, normalization, conversion, or truncation in `src/provider/default_provider_adaptors/default_utf8_string_adaptor.cpp`
- [X] T010 Define `default_provider()` as an exported `const Provider&` operation and declare the concrete default provider as a stateless implementation in `src/provider/default_provider.cppm`
- [X] T011 Implement each default-provider factory to validate only through the default adaptor constructors, create a fresh matching adaptor on every call, and use function-local static identity for stable concurrent access in `src/provider/default_provider.cpp`

**Checkpoint**: Provider contracts compile, every factory call returns exclusive ownership, and default temporary stores are ready for accessors.

---

## Phase 3: User Story 1 - Use byte and UTF-8 string values (Priority: P1) MVP Core

**Goal**: Give consumers concrete `ByteString` and `Utf8String` accessors with exact type retention, provider delegation, storage-bound validation, comparison, copy, move, and read-only behavior.

**Independent Test**: Construct each accessor with supported access-level types and counting adaptors, then verify exact reads and writes, diagnostics, fixed limits, comparison, independent copies, move ownership, read-only rejection, and unchanged state after rejected operations.

### Tests for User Story 1

- [X] T012 [P] [US1] Add contract-first tests for `ByteString` construction validation, exact type retention, default and custom storage, all fixed-boundary outcomes, embedded null data, all comparisons, copy and move semantics, self-assignment, read-only behavior, and exact single delegation in `tests/unit/byte_string_accessor_tests.cpp`
- [X] T013 [P] [US1] Add contract-first tests for `Utf8String` construction validation, exact type retention, default and custom storage, Fixed Capacity boundaries measured in UTF-8 code units, empty and multi-code-unit values, all comparisons, copy and move semantics, self-assignment, read-only behavior, and exact single delegation in `tests/unit/utf8_string_accessor_tests.cpp`

### Implementation for User Story 1

- [X] T014 [P] [US1] Define `data.byte_string_accessor` with deleted default construction, type-only and exclusive-adaptor constructors, copy and `noexcept` move constructors, copy assignment, deleted move assignment, exact type accessors, `set`, `get`, comparison operations, and Doxygen public-contract comments in `src/values/primitives/byte_string.cppm`
- [X] T015 [P] [US1] Define `data.utf8_string_accessor` with deleted default construction, type-only and exclusive-adaptor constructors, copy and `noexcept` move constructors, copy assignment, deleted move assignment, exact type accessors, `set`, `get`, comparison operations, and Doxygen public-contract comments in `src/values/primitives/utf8_string.cppm`
- [X] T016 [US1] Implement `ByteString` validation and diagnostics in `src/values/primitives/byte_string.cpp`: reject null or non-Access types with `"String type must be access level."`, reject non-Byte encoding with `"String type encoding must be Byte."`, reject a null adaptor with the established `"Adaptor must not be null."` diagnostic, and validate type before adaptor
- [X] T017 [US1] Implement `ByteString` storage and ownership in `src/values/primitives/byte_string.cpp`: type-only construction creates a default-provider adaptor, copy construction reads once into a fresh default adaptor, move construction transfers type/adaptor/read-only state without reads, copy assignment runs read-only and storage validation before one destination `set`, and self-assignment remains unchanged
- [X] T018 [US1] Implement `ByteString` operations in `src/values/primitives/byte_string.cpp`: enforce "Fixed Size and Fixed Capacity storage MUST impose their configured nonzero value as a maximum accepted length" while Initial Capacity and Variable Size permit growth, delegate each valid `set` and `get` exactly once with the exact stored type, preserve failures unchanged, and compare current views with all six C++ comparison operations
- [X] T019 [US1] Implement `Utf8String` validation and diagnostics in `src/values/primitives/utf8_string.cpp`: reject null or non-Access types with `"String type must be access level."`, reject non-UTF-8 encoding with `"String type encoding must be Utf8."`, reject a null adaptor with the established `"Adaptor must not be null."` diagnostic, and validate type before adaptor
- [X] T020 [US1] Implement `Utf8String` storage and ownership in `src/values/primitives/utf8_string.cpp`: type-only construction creates a default-provider adaptor, copy construction reads once into a fresh default adaptor, move construction transfers type/adaptor/read-only state without reads, copy assignment runs read-only and storage validation before one destination `set`, and self-assignment remains unchanged
- [X] T021 [US1] Implement `Utf8String` operations in `src/values/primitives/utf8_string.cpp`: enforce "Fixed Capacity MUST impose its configured nonzero value as a maximum accepted byte length" while Initial Capacity and Variable Size permit growth, delegate each valid `set` and `get` exactly once with the exact stored type, preserve failures unchanged, and compare current views with all six C++ comparison operations

**Checkpoint**: Both concrete accessors pass their focused suites without depending on `Value`.

---

## Phase 4: User Story 2 - Connect external data sources through providers (Priority: P1)

**Goal**: Allow external providers to create counting or failure-producing adaptors without changing concrete accessor behavior.

**Independent Test**: Implement a test provider and both adaptor kinds, request both kinds, construct accessors from the exclusive owners, then verify exact types, one-call delegation, unchanged exception propagation, null rejection, and invalid-update short-circuiting.

### Tests for User Story 2

- [X] T022 [US2] Add a test `Provider` that records byte and UTF-8 factory calls, returns exclusive counting adaptors, and verifies stable exact type pointers, ownership transfer, and unchanged factory failures in `tests/unit/provider_tests.cpp`
- [X] T023 [US2] Extend `tests/unit/provider_tests.cpp` with adaptor-backed `ByteString` and `Utf8String` cases that prove accepted reads and writes reach the matching adaptor exactly once, read/update failures propagate unchanged, null adaptors are rejected, and over-bound or read-only updates do not delegate

**Checkpoint**: The provider extension point is independently validated through both public string accessor kinds.

---

## Phase 5: User Story 3 - Use the default provider without setup (Priority: P1)

**Goal**: Make ordinary string construction deterministic and self-contained through one stateless predefined provider.

**Independent Test**: Obtain the default provider repeatedly and concurrently, create adaptors for every supported storage mode, then verify identity, initialization, exact round trips, growth, and independent lifetimes.

### Tests for User Story 3

- [X] T024 [US3] Add `default_provider()` tests for stable repeated identity, stateless concurrent factory use, fresh per-call adaptors, exact byte/UTF-8 types, and exclusive ownership in `tests/unit/default_provider_tests.cpp`
- [X] T025 [US3] Add default-adaptor tests for Byte Fixed Size `resize(n)`, Byte Fixed/Initial Capacity `reserve(n)`, UTF-8 Fixed/Initial Capacity `reserve(n)`, Variable Size empty initialization, growth beyond Initial Capacity, embedded nulls, multi-code-unit UTF-8 views, independent stores, and borrowed-view lifetime until mutation or destruction in `tests/unit/default_provider_tests.cpp`

**Checkpoint**: Repeated no-setup construction succeeds with one provider identity and correctly initialized temporary storage.

---

## Phase 6: User Story 4 - Store and inspect string values through Value (Priority: P1)

**Goal**: Add string views and accessors to the existing `Value` abstraction while preserving numeric behavior, ownership, diagnostics, and mismatch validation.

**Independent Test**: Construct `Value` objects from both C++ string views and every supported access-level string storage mode, then copy, move, assign, narrow, and reject unlike kinds before provider access.

### Tests for User Story 4

- [X] T026 [P] [US4] Extend compile-time and runtime tests so `data_type_for<std::string_view>()` returns `byte_string()`, `data_type_for<std::u8string_view>()` returns `utf8_string()`, unsupported owned string mappings remain rejected, and all numeric mappings remain unchanged in `tests/unit/data_type_for_tests.cpp`
- [X] T027 [P] [US4] Extend `Value` tests for direct byte/UTF-8 view construction, type-directed string construction, `supported_value_accessor` membership, `as` diagnostics, independent copy snapshots, move ownership, matching assignment with retained destination type, unlike-kind rejection before reads/writes, self-assignment, read-only assignment failure, and numeric regression behavior in `tests/unit/value_tests.cpp`

### Implementation for User Story 4

- [X] T028 [US4] Import the string type and string-view headers, extend `supported_cpp_value` to the two exact view types, and add compile-time branches returning the predefined `byte_string()` or `utf8_string()` data type in `src/types/data_type_for.cppm`
- [X] T029 [US4] Import `data.byte_string_accessor` and `data.utf8_string_accessor`, extend `supported_value_accessor`, and add explicit `std::string_view` and `std::u8string_view` constructors that initialize matching accessors without conversion in `src/values/value.cppm`
- [X] T030 [US4] Extend type-directed `make_accessor` to select the exact string accessor after Access-level and dynamic-type checks, and add byte/UTF-8 string branches to copy construction in `src/values/value.cpp`
- [X] T031 [US4] Extend `Value::operator=` in `src/values/value.cpp` with matching byte and matching UTF-8 assignments, retain the destination type and storage owner, and reject unlike identifiers before any source read or destination update using the existing mismatch diagnostic

**Checkpoint**: String `Value` construction, copy, move, assignment, and narrowing pass independently, and all existing numeric scenarios continue to pass.

---

## Final Phase: Polish & Cross-Cutting Concerns

**Purpose**: Complete public documentation, build integration validation, and the feature-wide regression gate.

- [X] T032 Review every new public declaration in `src/provider/provider.cppm`, `src/provider/default_provider.cppm`, `src/provider/adaptors/primitive_adaptors/byte_string_adaptor.cppm`, `src/provider/adaptors/primitive_adaptors/utf8_string_adaptor.cppm`, `src/values/primitives/byte_string.cppm`, `src/values/primitives/utf8_string.cppm`, and `src/values/value.cppm` for accurate Doxygen ownership, failure, view-lifetime, constructor, and diagnostic documentation
- [X] T033 Build the `data_library_tests` target using the CMake source and module registrations in `src/CMakeLists.txt` and `tests/CMakeLists.txt`, then resolve all compiler, module-import, and link diagnostics
- [X] T034 Run the focused Google Test filters for provider, default provider, byte accessor, UTF-8 accessor, type mapping, and `Value` suites registered by `tests/CMakeLists.txt` and fix every failure without weakening assertions
- [X] T035 Run the complete CTest suite according to `specs/007-provider-string-accessors/quickstart.md` and verify existing data types, compatibility, descriptions, predefined types, numeric accessors, comparisons, ownership, and read-only tests remain passing
- [X] T036 Recheck every success criterion and edge case in `specs/007-provider-string-accessors/spec.md` against the completed implementation and tests, then document any residual gap as an explicit task in `specs/007-provider-string-accessors/tasks.md`

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies; starts immediately.
- **Foundational (Phase 2)**: Depends on Setup and blocks all user stories.
- **User Story 1 (Phase 3)**: Depends on Foundational completion.
- **User Story 2 (Phase 4)**: Depends on Foundational completion and the concrete accessors from User Story 1.
- **User Story 3 (Phase 5)**: Depends on Foundational completion; it can execute alongside User Story 1 after the interfaces and default stores compile.
- **User Story 4 (Phase 6)**: Depends on User Stories 1 and 3 and can proceed after their focused checkpoints pass.
- **Polish (Final Phase)**: Depends on all desired user stories.

### User Story Dependency Graph

```text
Setup
  |
  v
Foundational Provider + Adaptor + Default Storage
  |                         |
  v                         v
US1 String Accessors      US3 Default Provider Validation
  |                         |
  v                         |
US2 External Provider Tests  |
  |                         |
  +------------+------------+
               |
               v
      US4 Value Integration
               |
               v
            Polish
```

### Within Each User Story

- Write and register tests before implementation tasks.
- Confirm the focused tests fail for the missing capability.
- Complete interface work before implementation work.
- Complete implementation and focused validation before the checkpoint.
- Keep exact type identity, validation order, ownership, and unchanged-on-failure guarantees visible in assertions.

### Parallel Opportunities

- T003 and T004 can proceed in parallel after Setup.
- T006 and T007 can proceed in parallel after adaptor contracts compile.
- T008 and T009 can proceed in parallel on their separate implementation files.
- T012 and T013 can proceed in parallel on separate accessor test files.
- T014 and T015 can proceed in parallel on separate module interfaces.
- T024 and T025 are sequential because both edit `tests/unit/default_provider_tests.cpp`.
- T026 and T027 can proceed in parallel on separate existing test files.

## Parallel Example: User Story 1

```text
Task T012: Add byte accessor contract tests in tests/unit/byte_string_accessor_tests.cpp
Task T013: Add UTF-8 accessor contract tests in tests/unit/utf8_string_accessor_tests.cpp

After T012 and T013:
Task T014: Define ByteString public module in src/values/primitives/byte_string.cppm
Task T015: Define Utf8String public module in src/values/primitives/utf8_string.cppm

After each interface:
Task T016-T018: Implement ByteString in src/values/primitives/byte_string.cpp
Task T019-T021: Implement Utf8String in src/values/primitives/utf8_string.cpp
```

---

## Implementation Strategy

### MVP First (User Story 1 Core)

1. Complete Phase 1 and Phase 2.
2. Complete Phase 3: User Story 1.
3. **STOP and VALIDATE**: Run both string accessor suites independently.
4. Demo concrete string values through custom or default adaptors.

### Incremental Delivery

1. Deliver shared provider/default-storage foundations.
2. Deliver core `ByteString` and `Utf8String` accessors (US1).
3. Validate external provider participation (US2).
4. Validate the no-setup default path (US3).
5. Add string views and accessors to `Value` (US4).
6. Run the focused and full CTest gates from `quickstart.md`.

### Parallel Team Strategy

With multiple developers:

1. One contributor completes the provider/adaptor foundation while another prepares the accessor test suites.
2. After the foundation compiles:
   - Developer A: ByteString implementation and tests.
   - Developer B: Utf8String implementation and tests.
   - Developer C: default-provider validation.
3. Merge the accessor work before external-provider and `Value` integration.
4. Run the final full CTest suite as one shared validation gate.

## Notes

- `[P]` tasks use different files and have no dependency on incomplete work.
- Story labels map every story-phase task to the specification.
- Each checkpoint is independently testable.
- Stop at a failed focused test before proceeding to the next checkpoint.
- Do not add Boolean, decimal, temporal, collection, set, map, or sequence accessor mappings.
