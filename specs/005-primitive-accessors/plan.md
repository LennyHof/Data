# Implementation Plan: Phase 4 Primitive Value Accessors

**Branch**: `005-primitive-accessors` | **Date**: 2026-12-10 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/005-primitive-accessors/spec.md` and
implementation constraints from `/SDDInput/Phase4PlanCpp.md`

## Summary

Add a common `Accessor` contract and three concrete numeric value accessors: `Int`,
`UInt`, and `Float`. Each accessor uses exactly one of embedded 64-bit storage or an
exclusively owned provider adaptor. Direct construction and copy construction create
embedded snapshots; provider-backed move construction transfers adaptor ownership.
All updates enforce permanent read-only state and the destination type's range before
changing storage or calling a provider.

Refine `AccessorId` so signed and unsigned integers, local and zoned times, and local
and zoned date-times select distinct stable identifiers. The implementation remains a
C++23 static library of named modules, uses CMake and GoogleTest, avoids `import std`,
and retains all existing type behavior.

## Technical Context

**Language/Version**: C++23 named modules, concepts, RTTI already used by the type
system, `std::variant`, `std::unique_ptr`, `std::shared_ptr`; no `import std`

**Primary Dependencies**: C++ standard library; GoogleTest v1.15.2 through the
existing CMake `FetchContent`

**Storage**: In-memory 64-bit value or one exclusively owned adaptor per concrete
accessor; no persistence in this phase

**Testing**: GoogleTest with CTest through the existing `data_library_tests` target

**Target Platform**: Windows, Visual Studio Code with CMake Tools, MSVC v143,
CMake 3.28+, Ninja

**Project Type**: Single C++ static library with a unit-test executable

**Performance Goals**: Embedded get/set and read-only checks are constant time;
embedded numeric access performs no provider allocation; provider operations occur
exactly once per valid delegated call

**Constraints**: Preserve every existing type contract; enforce exact diagnostics;
validate before provider delegation; propagate provider exceptions unchanged; copy
from either mode produces a mutable embedded snapshot; move preserves read-only state
and transfers provider ownership; no move assignment; one Doxygen comment format for
public APIs

**Scale/Scope**: Three existing identifier families refined by property; one base
accessor, three concrete accessors, three adaptor interfaces, and focused unit tests
for values, boundaries, ownership, failures, and comparison

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Pre-Phase-0 | Post-Phase-1 |
|---|---|---|---|
| I. Data Integrity First | Invalid values and invalid type/adaptor combinations must be rejected without corrupting an existing value | PASS - range and state checks precede writes and delegation | PASS - contracts define validation order, unchanged values on local rejection, and provider-failure propagation |
| II. Reproducible Workflows | Build, dependencies, and validation steps must be repeatable | PASS - existing pinned CMake/GoogleTest workflow remains | PASS - quickstart records configure, build, focused, and full CTest commands |
| III. Validation Before Delivery | Requirements and boundaries need proportionate automated checks | PASS - plan covers all three value kinds, all storage modes, ownership, failures, IDs, and regression | PASS - data model and contracts define scenarios for each requirement family |
| IV. Privacy and Least Privilege | Data handling must not add sensitive exposure | PASS - values stay in process and providers own their data | PASS - no credentials, persistence, logging, or external service is introduced |
| V. Simplicity and Traceability | Use the smallest coherent design and concise intent-focused comments | PASS - one shared state contract with three parallel concrete implementations | PASS - mutually exclusive `std::variant` state and one validation path per accessor keep invariants explicit |

No violations. Complexity Tracking is empty.

## Project Structure

### Documentation (this feature)

```text
specs/005-primitive-accessors/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
└── contracts/
    └── primitive-accessor-api.md
```

### Source Code (repository root)

```text
src/
├── CMakeLists.txt
├── types/
│   ├── accessor_id.cppm              # UPDATED: enum values and display names
│   ├── accessor_id.cpp               # UPDATED: complete refined name mapping
│   └── primitive_types/
│       ├── integer_type.cpp          # UPDATED: Int or UInt by signedness
│       ├── time_type.cpp             # UPDATED: Time or ZonedTime by mode
│       └── date_time_type.cpp        # UPDATED: DateTime or ZonedDateTime by mode
├── accessors/
    ├── accessor.cppm                  # NEW: common public contract
    ├── accessor.cpp                   # NEW: read-only state implementation
    └── primitive_types/
        ├── int.cppm                   # NEW: Int public interface
        ├── int.cpp                    # NEW: Int validation and storage behavior
        ├── uint.cppm                  # NEW: UInt public interface
        ├── uint.cpp                   # NEW: UInt validation and storage behavior
        ├── float.cppm                 # NEW: Float public interface
        └── float.cpp                  # NEW: Float validation and storage behavior
└── adaptors/
    └── primitive_types/
        ├── int_adaptor.cppm           # NEW: signed integer provider contract
        ├── uint_adaptor.cppm          # NEW: unsigned integer provider contract
        └── float_adaptor.cppm         # NEW: floating provider contract

tests/
├── CMakeLists.txt                     # UPDATED: register Phase 4 tests
└── unit/
    ├── accessor_id_tests.cpp          # UPDATED: refined ID mapping and names
    ├── int_accessor_tests.cpp         # NEW: signed value/provider tests
    ├── uint_accessor_tests.cpp        # NEW: unsigned value/provider tests
    ├── float_accessor_tests.cpp       # NEW: floating value/provider tests
    └── accessor_contract_tests.cpp    # NEW: read-only and common API tests
```

**Structure Decision**: Extend the existing single-library, module-per-class layout.
Accessor modules live below `src/accessors/`; adaptor interface modules live in the
parallel `src/adaptors/` folder. Concrete primitive accessors and adaptors are grouped
below their respective `primitive_types/` folders. No additional library, umbrella
wrapper, or provider implementation is needed.

## Implementation Strategy

1. Refine public type selection:
   - rename `AccessorId::Integer` to `AccessorId::Int`;
   - insert `UInt`, `ZonedTime`, and `ZonedDateTime` in the required order;
   - update display-name mapping and the constructors for integer, time, and date-time
     access-level types;
   - preserve all mappings at Compare level and for unrelated types.
2. Add the abstract `Accessor` module:
   - own the irreversible read-only flag;
   - expose `data_type()`, `set_read_only()`, and `is_read_only()`;
   - provide protected `ensure_mutable()` so every concrete update and copy assignment
     uses the same exact diagnostic.
3. Add one adaptor interface module per value kind:
   - place adaptor modules under `src/adaptors/primitive_types/`, parallel to concrete
     accessor modules under `src/accessors/primitive_types/`;
   - pure virtual `set(type, value)` and `get(type)` operations;
   - use `const IntegerType&` or `const FloatType&` so providers observe the unchanged
     immutable associated type;
   - use unique ownership at the accessor boundary.
4. Implement each concrete accessor with a `std::variant`:
   - the active alternatives are one primitive value and one `std::unique_ptr` to the
     matching adaptor;
   - direct value construction selects embedded storage and the matching predefined
     64-bit type;
   - adaptor construction validates type level, integer signedness, and adaptor
     presence before moving ownership;
   - get and set dispatch by active alternative and never catch provider exceptions.
   - keep repeated implementation-only validation in each module rather than export a
     shared detail API; use internal partitions if a later extraction creates a
     definition shared by one module's units;
   - use concepts for genuinely generic constraints instead of SFINAE; fixed public
     value and provider signatures remain non-templated because they are part of
     the required contract.
5. Enforce lifetime and assignment rules:
   - copy construction reads once, stores an embedded snapshot, and starts mutable;
   - move construction retains read-only state, copies embedded values, and moves
     provider handles;
   - copy assignment reads the source, validates the destination, and preserves the
     destination's associated type and active storage mode;
   - declare move assignment deleted; forbid default construction explicitly.
6. Validate numeric writes:
   - compute signed or unsigned limits from the associated `IntegerStorage`;
   - compute finite bounds from the associated `FloatStorage`;
   - reject NaN and both infinities together with out-of-range floating values;
   - perform all local checks before any provider `set`.
7. Expose value comparison:
   - implement equality and three-way ordering from current `get()` values;
   - use strong ordering for integers and partial ordering for floating values;
   - do not add direct `Int`/`UInt` cross-kind comparison.
8. Add focused GoogleTest coverage:
   - exact constructor and update diagnostics;
   - all range boundaries and just-outside values;
   - embedded and provider reads, writes, call counts, and unchanged type arguments;
   - copy, move, assignment, self-assignment, and read-only behavior;
   - provider exceptions and no rollback assumptions;
   - all refined identifier names, values, and modes;
   - compile-time assertions for deleted construction and move assignment.

## Phase 0: Research and Decisions

All `NEEDS CLARIFICATION` items are resolved by the existing project conventions,
the Phase 4 specification, and `Phase4PlanCpp.md`. See [research.md](./research.md).

## Phase 1: Design and Contracts

The entity model and state invariants are in [data-model.md](./data-model.md).
The public module, constructor, adaptor, operation, and diagnostic contract is in
[contracts/primitive-accessor-api.md](./contracts/primitive-accessor-api.md).
End-to-end validation commands and scenarios are in [quickstart.md](./quickstart.md).
