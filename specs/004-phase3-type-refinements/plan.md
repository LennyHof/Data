# Implementation Plan: Phase 3 Type System Refinements

**Branch**: `004-phase3-type-refinements` | **Date**: 2026-11-20 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/004-phase3-type-refinements/spec.md` and
implementation constraints from `/SDDInput/Phase3PlanCpp.md`

## Summary

Refactor the Phase 2 C++ type system so that `DataType` and `DataTypeCategory` are
specializations of `Type`, rather than content owned by a wrapping `Type`. Move identity,
level, description caching, comparability, compatibility entry points, and accessor
identification into the common `Type` root. Preserve all previous construction,
description, compatibility, level, and predefined-type behavior.

Each concrete factory and predefined accessor will return
`std::shared_ptr<const ConcreteKind>`, which remains implicitly usable as
`std::shared_ptr<const Type>`. `Type::as<T>()` will return
`std::shared_ptr<const T>` for any valid concrete or intermediate hierarchy type.
The returned handle will alias the original shared owner, so it keeps the complete
object alive. Add the fixed `AccessorId` enumeration and assign one immutable optional
identifier when, and only when, a concrete data type is at the Access level.

The implementation remains a C++23 static library built with CMake and named modules.
Each class stays in its own module, `.cppm` interface and internal partition units are
used, non-trivial definitions stay in `.cpp` implementation units, and standard
library headers are included from the global module fragment. No `import std` is
introduced.

## Technical Context

**Language/Version**: C++23 named modules, RTTI for checked hierarchy narrowing, concepts, `std::optional`, `std::shared_ptr`; no `import std`

**Primary Dependencies**: C++ standard library; GoogleTest v1.15.2 through existing CMake `FetchContent`

**Storage**: N/A (immutable in-memory type objects)

**Testing**: GoogleTest with CTest through the existing `data_library_tests` target

**Target Platform**: Windows, Visual Studio Code with CMake Tools, MSVC v143, CMake 3.28+, Ninja

**Project Type**: Single C++ static library with a unit-test executable

**Performance Goals**: Identity, level, accessor-ID, and comparability queries remain O(1); compatibility remains proportional to nested constraint depth; description construction occurs once per type object

**Constraints**: Preserve all Phase 2 observable behavior; exact mismatch diagnostics remain; all type objects are immutable and non-copyable; factories and predefined accessors share ownership; one description cache exists per complete type object; API Doxygen comments contain no specification references; implementation comments use concise plain English

**Scale/Scope**: Refactor 16 concrete type kinds and 4 intermediate hierarchy levels; update existing factories, 38 predefined accessors, the narrowing contract, and the unit suite

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Pre-Phase-0 | Post-Phase-1 |
|---|---|---|---|
| I. Data Integrity First | Invalid construction and mismatched narrowing continue to reject instead of returning corrupted state; immutable common fields are assigned once | PASS - shared-base design retains validation and checked narrowing | PASS - constructors initialize `Type` once; `as<T>()` checks the dynamic hierarchy before returning an aliasing handle |
| II. Reproducible Workflows | Build, dependencies, and checks are recorded and repeatable | PASS - existing CMake and pinned GoogleTest remain | PASS - quickstart records configure, build, and CTest commands |
| III. Validation Before Delivery | Boundary and regression tests cover changed contracts | PASS - plan covers all factories, accessors, hierarchy levels, lifetime, and accessor-ID mappings | PASS - contracts and quickstart define regression and new-behavior scenarios |
| IV. Privacy and Least Privilege | No new sensitive data or external access | PASS - feature handles abstract type metadata only | PASS - no credentials, external services, or personal data are introduced |
| V. Simplicity and Traceability | Reuse one common abstraction and record structural decisions; comments remain concise and intent-focused | PASS - design removes duplicated state rather than adding parallel wrappers | PASS - one cache and one compatibility entry point live in `Type`; decisions and API shape are documented in research and contracts |

No violations. Complexity Tracking is empty.

## Project Structure

### Documentation (this feature)

```text
specs/004-phase3-type-refinements/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
└── contracts/
    └── phase3-type-api.md
```

### Source Code (repository root)

```text
CMakeLists.txt                         # Existing top-level CMake 3.28+ configuration
src/
├── CMakeLists.txt                     # Add data.accessor_id module units
└── types/
    ├── accessor_id.cppm               # NEW: fixed AccessorId enumeration and name helper
    ├── accessor_id.cpp                # NEW: name mapping implementation
    ├── type.cppm                      # UPDATED: polymorphic root, common state, shared as<T>()
    ├── type.cpp                       # UPDATED: common behavior and checked hierarchy dispatch
    ├── data_type.cppm                 # UPDATED: derives from Type; no local common fields/cache
    ├── data_type.cpp                  # UPDATED: provided/required Type dispatch
    ├── primitive_type.cppm            # UPDATED: derives through DataType; intermediate marker
    ├── composite_type.cppm            # UPDATED: derives through DataType; intermediate marker
    ├── data_type_category.cppm        # UPDATED: derives from Type; no local common fields/cache
    ├── data_type_category.cpp         # UPDATED: compatibility dispatch from Type
    ├── primitive_types/               # UPDATED: concrete constructors initialize Type through DataType
    ├── composite_types/               # UPDATED: concrete factory return types
    └── categories/                    # UPDATED: concrete factory return types

tests/
├── CMakeLists.txt                     # Add the Phase 3 unit files
└── unit/
    ├── type_as_tests.cpp              # UPDATED: shared handles + concrete/intermediate narrowing
    ├── predefined_types_tests.cpp     # UPDATED: concrete return-handle assertions
    ├── type_hierarchy_tests.cpp       # NEW: inheritance and compatibility regression
    ├── factory_result_tests.cpp      # NEW: concrete return types for every factory
    ├── accessor_id_tests.cpp          # NEW: complete mapping and absence matrix
    ├── description_cache_tests.cpp    # NEW: repeated/concurrent access regression
    └── [existing test files]          # Preserve and mechanically adapt handle shapes
```

**Structure Decision**: Extend the existing single static-library/module layout. The
refactor does not justify another project or wrapper library. `AccessorId` is a public
API enum, so it receives its own module beside `TypeId` rather than an internal detail
partition. Every concrete class remains in its existing module and folder.

## Implementation Strategy

1. Reverse the ownership hierarchy without changing semantic methods:
   - Make `Type` a polymorphic, non-copyable abstract common root.
   - Derive `DataType` and `DataTypeCategory` from `Type`.
   - Derive existing primitive/composite intermediate abstractions from `DataType`.
   - Keep each concrete class final and preserve its `kTypeId`.
2. Move the common representation to `Type`: `TypeId`, `TypeLevel`,
   `values_comparable`, optional `AccessorId`, and the sole `DescriptionCache`.
   Description virtual dispatch remains behind `Type::describe()`.
3. Preserve compatibility dispatch through one virtual entry point owned by `Type`.
   `DataType` and `DataTypeCategory` perform the old concrete dispatch after narrowing
   their peer's hierarchy level.
4. Make `Type` derive from `std::enable_shared_from_this<Type>`. Constrain `as<T>()`
   to descendants of `Type`, dynamically verify the requested hierarchy, and return
   an aliasing `std::shared_ptr<const T>` from the original shared owner.
5. Give intermediate abstractions stable requested-kind names. Concrete requests use
   their existing `TypeId`; mismatches retain
   `Type object's type is [actual], not [requested].`.
6. Add `AccessorId` as a 15-member fixed enumeration. Concrete constructors compute
   the optional identifier from the already-computed Access level and relevant
   properties, then pass it to the `Type` initialization.
7. Change all `make_*`, predefined, and prebuilt functions to return
   `std::shared_ptr<const ConcreteKind>`. Construct concrete objects directly with
   `std::make_shared<const ConcreteKind>`.
8. Mechanically update tests and call sites for `shared_ptr` narrowing and add compile
   and runtime assertions for every factory, predefined, intermediate target, lifetime,
   and accessor-ID mapping.

## Complexity Tracking

No constitution violations require justification.
