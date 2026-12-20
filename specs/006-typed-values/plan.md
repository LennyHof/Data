# Implementation Plan: Phase 5 Typed Values

**Branch**: `006-typed-values` | **Date**: 2026-12-18 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/006-typed-values/spec.md` and
implementation constraints from `/SDDInput/Phase5PlanCpp.md`

## Summary

Add a `data_type_for` facility for the ten supported fixed-width C++ numeric
types, extend `Int`, `UInt`, and `Float` with type-directed zero-initialized
constructors, and add one `Value` class that exclusively owns exactly one
initialized numeric accessor. `Value` will support copy, move, copy assignment,
data-type construction, direct C++ numeric construction, and safe concrete
accessor narrowing.

The implementation remains a C++23 static library of named modules. It uses
concepts to constrain generic APIs, retains CMake and GoogleTest, avoids
`import std`, and delegates numeric validation and provider behavior to the
existing concrete accessors.

## Technical Context

**Language/Version**: C++23 named modules; concepts; `std::unique_ptr`,
`std::shared_ptr`, and the existing RTTI-based polymorphism; no `import std`

**Primary Dependencies**: C++ standard library, including fixed-width integer
and extended floating-point types; GoogleTest v1.15.2 through the existing
CMake `FetchContent`

**Storage**: In-process access through one exclusively owned `Accessor` per
initialized `Value`; the contained concrete accessor retains its existing
embedded or adaptor-backed storage

**Testing**: GoogleTest with CTest through the existing `data_library_tests`
target, including compile-time API assertions

**Target Platform**: Windows, Visual Studio 2022 with MSVC v143, Ninja, CMake
3.28+, and Visual Studio Code CMake Tools

**Project Type**: Single C++ static library with one unit-test executable

**Performance Goals**: Numeric mapping and accessor selection are compile-time or
constant-time dispatch; `Value` adds no additional provider call, allocation,
or copy beyond the existing concrete accessor operation

**Constraints**: Preserve exact data types and accessor ownership; reject invalid
construction before a usable wrapper exists; keep destination type and storage
mode on copy assignment; preserve read-only and provider failure behavior;
throw `std::invalid_argument` for `Value` validation and mismatch failures;
leave move assignment unavailable; use concise Doxygen API documentation without
specification references

**Scale/Scope**: Ten compile-time C++ mappings, three type-directed accessor
constructors, one `Value` module, and focused boundary, ownership, narrowing,
diagnostic, and regression tests

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Pre-Phase-0 | Post-Phase-1 |
|---|---|---|---|
| I. Data Integrity First | Invalid types, mismatched accessor kinds, and invalid values must fail without creating or corrupting a `Value` | PASS - concrete validation precedes ownership publication and assignment | PASS - the data model records validation order, destination retention, and exception behavior |
| II. Reproducible Workflows | The design must retain a recorded and repeatable build/test path | PASS - the pinned CMake/GoogleTest workflow remains unchanged | PASS - quickstart records configure, focused test, and full test commands |
| III. Validation Before Delivery | Every public construction, ownership, narrowing, and failure path needs proportional checks | PASS - all requirement families map to focused tests | PASS - contracts enumerate compile-time and runtime scenarios |
| IV. Privacy and Least Privilege | The feature must not add external exposure or unsafe data handling | PASS - it only wraps existing in-process accessors | PASS - provider state and exceptions remain behind existing interfaces |
| V. Simplicity and Traceability | Prefer the smallest module design that preserves the invariant and records material decisions | PASS - one owner and three existing concrete kinds need no new storage abstraction | PASS - the design reuses accessor validation and avoids duplicate provider/value state |

No violations. Complexity Tracking is empty.

## Project Structure

### Documentation (this feature)

```text
specs/006-typed-values/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
└── contracts/
    └── typed-value-api.md
```

### Source Code (repository root)

```text
src/
├── CMakeLists.txt
├── types/
│   └── data_type_for.cppm             # NEW: constrained C++ type mappings
├── accessors/
│   └── primitive_types/
│       ├── int.cppm                   # UPDATED: type constructor and stable ID
│       ├── int.cpp                    # UPDATED: type-directed validation/init
│       ├── uint.cppm                  # UPDATED: type constructor and stable ID
│       ├── uint.cpp                   # UPDATED: type-directed validation/init
│       ├── float.cppm                 # UPDATED: type constructor and stable ID
│       └── float.cpp                  # UPDATED: type-directed validation/init
└── values/
    ├── value.cppm                     # NEW: public Value class and generic API
    └── value.cpp                      # NEW: polymorphic ownership dispatch

tests/
├── CMakeLists.txt                     # UPDATED: register Phase 5 tests
└── unit/
    ├── data_type_for_tests.cpp        # NEW: all ten exact mappings
    └── value_tests.cpp                # NEW: construction, assignment, narrowing
```

**Structure Decision**: Extend the existing single-library, module-per-class
layout. Put the mapping beside the type modules, and put the single wrapper
class in a `values/` folder. Keep generic constraints and templates in module
interfaces; put non-trivial polymorphic dispatch and validation in the `Value`
implementation unit. Reuse the existing accessor and adaptor modules without
adding a parallel storage layer.

## Implementation Strategy

1. Add a `supported_cpp_value` concept and `data_type_for<T>()` template in
   `data.data_type_for`:
   - accept only the ten explicitly mapped fixed-width integer and floating
     types;
   - return the corresponding predefined access-level type;
   - make unsupported C++ types fail at compile time;
   - include the standard fixed-width and floating-point declarations in the
     global module fragment instead of importing `std`.
2. Extend each concrete numeric accessor:
   - add a constructor from its exact shared `IntegerType` or `FloatType`;
   - validate non-null, Access-level state, and integer signedness in the
     established order;
   - initialize embedded storage to zero while preserving the exact supplied
     type;
   - expose a stable static `AccessorId` member used by generic narrowing.
3. Add `Value` as the sole owner of one `std::unique_ptr<Accessor>`:
   - delete default and move assignment operations;
   - copy by inspecting the source identifier and copying `Int`, `UInt`, or
     `Float`;
   - move by transferring the unique pointer without reading a provider;
   - accept an initialized supported concrete accessor by move;
   - reject missing, Compare-level, or unsupported data types before ownership
     publication.
4. Add construction by data type:
   - validate that the type is non-null, Access-level, and has an identifier;
   - dispatch `Int`, `UInt`, or `Float` from the identifier;
   - construct the concrete accessor through its type-only zero constructor;
   - report unsupported identifiers by name with `std::invalid_argument`.
5. Add constrained construction from C++ values:
   - resolve `data_type_for<T>()`;
   - create the matching type-directed accessor;
   - initialize it through the concrete accessor's existing `set` operation so
     finite/range validation and the mapped storage width remain authoritative;
   - publish the `Value` only after construction and initialization succeed.
6. Implement copy assignment:
   - compare accessor identifiers before dereferencing concrete accessors or
     reading either provider;
   - on unlike identifiers, throw the exact required diagnostic and leave the
     destination unchanged;
   - on matching identifiers, invoke the concrete accessor's copy assignment so
     the destination retains its type, storage mode, and read-only/provider rules.
7. Implement `data_type()` and `as<T>()`:
   - return the contained accessor's data type;
   - constrain `as<T>()` to the three supported accessor types;
   - compare `T::kAccessorId` before casting;
   - return `T&` from a mutable `Value` and `const T&` from an immutable `Value`;
   - throw the exact required mismatch diagnostic before the downcast.
8. Add focused tests:
   - exact pointer identity for all ten `data_type_for` mappings;
   - zero initialization for every supported predefined numeric type;
   - null, Compare-level, signedness, unsupported-identifier, range, and
     non-finite failures;
   - every construction path and moved accessor storage mode;
   - copy, move, same-kind and unlike-kind assignment, read-only behavior,
     provider call counts, and exception propagation;
   - const and mutable narrowing, exact mismatch diagnostics, and compile-time
     availability of required and deleted operations.

## Phase 0: Research and Decisions

No `NEEDS CLARIFICATION` items remain. See [research.md](./research.md) for
the resolved ownership, dispatch, mapping, failure, and module decisions.

## Phase 1: Design and Contracts

The entity invariants and state transitions are in [data-model.md](./data-model.md).
The public module and diagnostic contract is in
[contracts/typed-value-api.md](./contracts/typed-value-api.md).
End-to-end validation commands and scenarios are in [quickstart.md](./quickstart.md).
