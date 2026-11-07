# Implementation Plan: Phase 1 Type System

**Branch**: `002-phase1-type-system` | **Date**: 2026-11-06 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/002-phase1-type-system/spec.md`

**Note**: This template is filled in by the `/speckit-plan` command; its definition describes the execution workflow.

## Summary

Implement the type side of the Data Library: immutable `Type` objects that hold exactly one
data type (Integer, Float, String, List, Sequence) or one data type category (Numeric,
Collection, Sequenceable), report a Compare or Access level, describe themselves with stable
type ID names and `None` markers for unspecified properties, and answer provided-vs-required
compatibility checks with both a boolean result and a detailed diagnostic that reports the
first incompatibility found at its (possibly nested) position.

Technical approach: a C++23 static library built with CMake for use in Visual Studio Code.
Each class lives in its own C++ module: a `.cppm` module interface unit exports the class,
non-trivial method/function definitions live in module implementation units (`.cpp`), and
definitions used by multiple modules that are not part of the public interface live in
internal partitions (`.cppm`) of a library-internal detail module. Concrete primitive types,
concrete composite types, and concrete categories are grouped into folders by base type, and
each concrete type module also exports its predefined/prebuilt type constants as accessor
functions returning shared pointers to type objects. `Type` is non-copyable (deleted copy
constructor and copy assignment), owns its single data type or category through
`std::unique_ptr`, and circulates exclusively as `std::shared_ptr<const Type>` returned by
factory functions. Each concrete type computes and stores its immutable level during
construction. Data types and data type categories build and cache their descriptions on
first use via thread-safe one-time initialization. The standard library is consumed through
`#include` in the global module fragment (no `import std`). Concepts constrain templated
factory and comparison helpers. Invalid type definitions are rejected by throwing
`std::invalid_argument` carrying the exact diagnostic text mandated by the spec. Validation
uses GoogleTest driven by CTest.

## Technical Context

**Language/Version**: C++23 (named modules, `std::optional`, `std::expected`-free design, concepts; no `import std`)

**Primary Dependencies**: C++ standard library only for the library itself; GoogleTest (via CMake `FetchContent`) for tests

**Storage**: N/A (in-memory immutable type descriptions only)

**Testing**: GoogleTest + CTest (`ctest` from the CMake build)

**Target Platform**: Windows desktop, Visual Studio Code with the CMake Tools extension, MSVC v143 (VS 2022 17.10+) toolchain, Ninja or Visual Studio generator

**Project Type**: Single static library + unit test suite

**Performance Goals**: Type construction and compatibility checks are O(nesting depth); compute each concrete type's level once during construction and each data type's or category's description once on first use; no measurable latency targets required — all operations complete in microseconds at the expected nesting depths (< 10 levels)

**Constraints**: Deterministic, allocation-light semantics; immutable, non-copyable types after construction, passed as shared pointers; diagnostics must reproduce the exact spec-mandated text; comments follow ASD-STE100 / Zinsser per the constitution; Doxygen API comments carry no spec requirement references (such as "FR-006") — such references are allowed only in implementation comments; public naming uses `type_id_name` (not `short_name`), `Type` exposes no name accessor of its own, and "supported types" is the term for the initial types

**Scale/Scope**: 8 supported type identifiers, 5 concrete data types, 3 categories, 18 named modules (interface units plus internal partitions and implementation units), 20 predefined type constants (exported from their concrete type modules as accessor functions returning shared pointers), 30 functional requirements

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Pre-Phase-0 | Post-Phase-1 |
|-----------|------|-------------|--------------|
| I. Data Integrity First | Invalid type definitions are rejected with the exact diagnostics (FR-012, FR-017); compatibility rules never silently coerce | PASS — spec mandates rejection + diagnostic text; design uses throwing factories | PASS — `std::invalid_argument` with mandated text; immutable `Type` prevents post-construction corruption |
| II. Reproducible Workflows | Builds and tests are repeatable from recorded inputs | PASS — CMake presets pin generator/toolchain; GoogleTest pinned to a tagged release | PASS — `CMakePresets.json` + pinned FetchContent tag recorded in quickstart |
| III. Validation Before Delivery | Proportionate automated checks incl. boundary cases | PASS — unit tests planned per FR, incl. storage-size direction, recursive elements, category edges | PASS — contracts list testable behaviors; quickstart documents `ctest` run |
| IV. Privacy and Least Privilege | No sensitive data in code, tests, or artifacts | PASS — domain is abstract type descriptions; no personal or sensitive data exists | PASS — unchanged |
| V. Simplicity and Traceability | Simplest approach; decisions recorded; comment style rules | PASS — non-copyable shared types + small class hierarchy; decisions recorded in research.md | PASS — constructor-computed levels and one-time lazy descriptions (data types and categories) avoid repeated work; Doxygen comments in STE100 style without spec references |

No violations; Complexity Tracking is empty.

## Project Structure

### Documentation (this feature)

```text
specs/002-phase1-type-system/
├── plan.md              # This file (/speckit-plan command output)
├── research.md          # Phase 0 output (/speckit-plan command)
├── data-model.md        # Phase 1 output (/speckit-plan command)
├── quickstart.md        # Phase 1 output (/speckit-plan command)
├── contracts/           # Phase 1 output (/speckit-plan command)
│   └── type-system-api.md
└── tasks.md             # Phase 2 output (/speckit-tasks command - NOT created by /speckit-plan)
```

### Source Code (repository root)

```text
CMakeLists.txt                        # Top-level: C++23, modules, subdirectories
CMakePresets.json                     # Reproducible configure/build/test presets
src/
├── CMakeLists.txt                    # data_library static library target
└── types/
    ├── type.cppm                     # module data.type            — Type interface (non-copyable, unique_ptr content)
    ├── type.cpp                      # data.type implementation unit — non-trivial Type definitions
    ├── type_id.cppm                  # module data.type_id         — TypeId enum + type_id_name
    ├── type_id.cpp                   # data.type_id implementation unit — type_id_name mapping
    ├── type_level.cppm               # module data.type_level      — TypeLevel enum (Compare, Access)
    ├── storage.cppm                  # module data.storage         — Storage (mode + optional size/capacity)
    ├── storage.cpp                   # data.storage implementation unit — validation + rendering
    ├── compatibility.cppm            # module data.compatibility   — CompatibilityResult + detail report
    ├── detail/                       # library-internal shared definitions (not part of the public interface)
    │   ├── detail.cppm               # module data.detail          — primary interface aggregating the partitions below
    │   ├── lazy_description.cppm     # partition data.detail:lazy_description — one-time description cache
    │   └── diagnostics.cppm          # partition data.detail:diagnostics — mandated diagnostic text + throw helpers
    ├── data_type.cppm                # module data.data_type       — DataType base + lazy description
    ├── data_type.cpp                 # data.data_type implementation unit
    ├── primitive_type.cppm           # module data.primitive_type  — PrimitiveType abstract base
    ├── composite_type.cppm           # module data.composite_type  — CompositeType abstract base
    ├── data_type_category.cppm       # module data.data_type_category — DataTypeCategory base + lazy description
    ├── data_type_category.cpp        # data.data_type_category implementation unit
    ├── primitive_types/              # concrete primitive types (folder by base type)
    │   ├── integer_type.cppm         # module data.integer_type    — IntegerType + predefined Integer accessors
    │   ├── integer_type.cpp          # data.integer_type implementation unit
    │   ├── float_type.cppm           # module data.float_type      — FloatType + predefined Float accessors
    │   ├── float_type.cpp            # data.float_type implementation unit
    │   ├── string_type.cppm          # module data.string_type     — StringType + predefined String accessors
    │   └── string_type.cpp           # data.string_type implementation unit
    ├── composite_types/              # concrete composite types (folder by base type)
    │   ├── list_type.cppm            # module data.list_type       — ListType + predefined List accessor
    │   ├── list_type.cpp             # data.list_type implementation unit
    │   ├── sequence_type.cppm        # module data.sequence_type   — SequenceType + predefined Sequence accessor
    │   └── sequence_type.cpp         # data.sequence_type implementation unit
    └── categories/                   # concrete data type categories (folder by base type)
        ├── numeric_category.cppm     # module data.numeric_category     — + predefined Numeric accessor
        ├── numeric_category.cpp      # data.numeric_category implementation unit
        ├── collection_category.cppm  # module data.collection_category  — + predefined Collection accessor
        ├── collection_category.cpp   # data.collection_category implementation unit
        ├── sequenceable_category.cppm # module data.sequenceable_category — + predefined Sequenceable accessor
        └── sequenceable_category.cpp # data.sequenceable_category implementation unit
tests/
├── CMakeLists.txt                    # GoogleTest via FetchContent + CTest registration
└── unit/
    ├── type_identity_tests.cpp       # US4/FR-001..005: ids, names, descriptions, stable levels, immutability
    ├── type_level_tests.cpp          # US3/FR-021..023, FR-028: full level decision matrix
    ├── integer_type_tests.cpp        # FR-009, FR-022: encoding/storage rules, levels
    ├── float_type_tests.cpp          # FR-010, FR-022
    ├── string_type_tests.cpp         # FR-011, FR-012, FR-022, FR-029, FR-030: storage modes, diagnostics
    ├── list_type_tests.cpp           # FR-015..017, FR-023, FR-029, FR-030: recursion, diagnostics
    ├── sequence_type_tests.cpp       # FR-019, FR-023
    ├── category_tests.cpp            # FR-024..028: membership, category-vs-category
    ├── compatibility_tests.cpp       # FR-006..008: detailed checks, cross-kind rules
    └── predefined_types_tests.cpp    # FR-013, FR-018, FR-020, FR-024..026: predefined forms
```

**Structure Decision**: Single static library (`src/types/`) with unit tests (`tests/unit/`).
Each class has exactly one module interface unit (`.cppm`); non-trivial method/function
definitions live in module implementation units (`.cpp`) of the same module. Definitions
used by multiple modules that are not part of the public interface live in `.cppm` internal
partition files of the library-internal `data.detail` module, which is excluded from the
public, documented API. Concrete types are grouped into `primitive_types/`,
`composite_types/`, and `categories/` folders by their base type, per the plan instructions;
shared abstractions and enums sit directly in `src/types/`. Predefined/prebuilt type
constants are exported from their respective concrete type modules as accessor functions
returning `std::shared_ptr<const Type>` — there is no separate supported-types aggregation
module. No `phase1` folder is created.

## Complexity Tracking

> **Fill ONLY if Constitution Check has violations that must be justified**

No constitution violations; table intentionally empty.
