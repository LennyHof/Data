# Implementation Plan: Phase 2 Type Usability and Expansion

**Branch**: `004-phase2-type-enhancements` | **Date**: 2026-11-16 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/003-phase2-type-enhancements/spec.md`

**Note**: This template is filled in by the `/speckit-plan` command; its definition describes the execution workflow.

## Summary

Expand the Phase 1 type system while preserving its observable behavior. Add six primitive
types (Boolean, Decimal, Date, Time, DateTime, Duration) and two composite types (Set, Map),
expand the TypeId enumeration to 16 identifiers in the mandated order, grow the Numeric,
Collection, and Sequenceable categories to their new member sets, and add two usability
features to every type: a generic `as<T>()` accessor that returns the contained concrete
data type or category (throwing "Type object's type is [actual], not [requested]." on a
mismatch) and a values-are-comparable query with per-type and per-category rules.

Technical approach: extend the existing C++23 CMake static library (`data_library`) built
for Visual Studio Code and validated with GoogleTest/CTest. Each new class gets its own
named module: a `.cppm` interface unit, non-trivial definitions in a `.cpp` module
implementation unit, and library-internal shared definitions in `.cppm` internal partitions
of `data.detail`. New concrete types live in the existing `primitive_types/` and
`composite_types/` folders; category modules are updated in `categories/`. The standard
library is consumed through `#include` in the global module fragment (no `import std`).
`Type` keeps unique ownership of its single data type or category; all factories and
predefined/prebuilt accessors keep returning `std::shared_ptr<const Type>`. Each concrete
type computes its level — and now its values-are-comparable flag — once in its constructor.
`as<T>()` is a constrained member template (concepts select data types versus categories and
require a static `kTypeId`) that validates the identifier before a `static_cast` downcast.
Invalid definitions keep throwing `std::invalid_argument` with the exact mandated
diagnostics, now including `%1`/`%2` placeholder substitution for the new Decimal, Duration,
Set, and Map texts.

## Technical Context

**Language/Version**: C++23 (named modules with `.cppm` interface units and internal partitions, concepts, `std::optional`; no `import std` — standard headers are included in the global module fragment)

**Primary Dependencies**: C++ standard library only for the library itself; GoogleTest v1.15.2 (via CMake `FetchContent`) for tests

**Storage**: N/A (in-memory immutable type descriptions only)

**Testing**: GoogleTest + CTest (`ctest` from the CMake build), extending the existing `data_library_tests` target

**Target Platform**: Windows desktop, Visual Studio Code with the CMake Tools extension, MSVC v143 (VS 2022 17.10+) toolchain, CMake 3.28+ with `CXX_SCAN_FOR_MODULES`

**Project Type**: Single static library + unit test suite (existing `src/` + `tests/` layout)

**Performance Goals**: Type construction, compatibility checks, and comparability queries are O(nesting depth); levels and values-are-comparable flags are computed once in constructors; descriptions are built once on first use; `as<T>()` is a constant-time identifier check plus a `static_cast`

**Constraints**: Preserve all Phase 1 observable behavior (identity, properties, descriptions, levels, predefined forms, entry points, compatibility results) except the expressly expanded category membership; TypeId numeric values may be renumbered to the mandated order, but stable names must be exact; diagnostics must reproduce the exact spec-mandated text with `%1`/`%2` substituted; comments follow ASD-STE100 / Zinsser per the constitution; Doxygen API comments carry no spec requirement references (such as "FR-006") — such references are allowed only in implementation comments

**Scale/Scope**: 16 type identifiers, 13 concrete data types (9 primitive, 4 composite), 3 categories, 8 new concrete-type modules plus 2 new shared-enum modules (interface + implementation units), 18 new predefined type accessors (38 total), 23 functional requirements

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Pre-Phase-0 | Post-Phase-1 |
|-----------|------|-------------|--------------|
| I. Data Integrity First | Invalid definitions rejected with exact diagnostics (FR-007, FR-011, FR-014, FR-017); mismatched `as<T>()` throws instead of corrupting (FR-003); compatibility never silently coerces | PASS — spec mandates rejection + diagnostic text; design keeps throwing factories and adds a checked downcast | PASS — `std::invalid_argument` with mandated substituted text; `as<T>()` validates TypeId before any cast; immutable types prevent post-construction corruption |
| II. Reproducible Workflows | Builds and tests repeatable from recorded inputs | PASS — existing CMake + pinned GoogleTest tag unchanged | PASS — quickstart records configure/build/test commands; no new external dependencies |
| III. Validation Before Delivery | Proportionate automated checks incl. boundary cases | PASS — unit tests planned per FR, incl. Decimal precision bounds, Duration group/resolution matrix, ordered Set/Map comparability rejections, and Phase 1 regression suites | PASS — contracts list testable behaviors per type; quickstart documents `ctest` run |
| IV. Privacy and Least Privilege | No sensitive data in code, tests, or artifacts | PASS — domain is abstract type descriptions; no personal or sensitive data exists | PASS — unchanged |
| V. Simplicity and Traceability | Simplest approach; decisions recorded; comment style rules | PASS — new types reuse the existing DataType/CompositeType/Category hierarchy, lazy descriptions, and diagnostics helpers; decisions recorded in research.md | PASS — constructor-computed levels and comparability flags; one shared Ordering enum and one shared TimeMode enum instead of duplicates; Doxygen comments in STE100 style without spec references |

No violations; Complexity Tracking is empty.

## Project Structure

### Documentation (this feature)

```text
specs/003-phase2-type-enhancements/
├── plan.md              # This file (/speckit-plan command output)
├── research.md          # Phase 0 output (/speckit-plan command)
├── data-model.md        # Phase 1 output (/speckit-plan command)
├── quickstart.md        # Phase 1 output (/speckit-plan command)
├── contracts/           # Phase 1 output (/speckit-plan command)
│   └── phase2-type-api.md
└── tasks.md             # Phase 2 output (/speckit-tasks command - NOT created by /speckit-plan)
```

### Source Code (repository root)

```text
CMakeLists.txt                        # Existing top level (unchanged)
src/
├── CMakeLists.txt                    # UPDATED: add new module interface/implementation units
└── types/
    ├── type.cppm                     # UPDATED: as<T>() member template + concepts + values-comparable query
    ├── type.cpp                      # UPDATED: non-template Type additions
    ├── type_id.cppm                  # UPDATED: 16-identifier enum in the mandated order
    ├── type_id.cpp                   # UPDATED: type_id_name mapping for all 16 names
    ├── type_level.cppm               # Existing (unchanged)
    ├── storage.cppm / storage.cpp    # Existing (unchanged)
    ├── compatibility.cppm            # Existing (unchanged)
    ├── ordering.cppm                 # NEW: module data.ordering — Ordering enum (Ordered, Unordered) + ordering_name
    ├── ordering.cpp                  # NEW: data.ordering implementation unit
    ├── time_mode.cppm                # NEW: module data.time_mode — TimeMode enum (Local, Zoned) + time_mode_name
    ├── time_mode.cpp                 # NEW: data.time_mode implementation unit
    ├── detail/
    │   ├── detail.cppm               # Existing primary interface (unchanged)
    │   ├── lazy_description.cppm     # Existing (unchanged)
    │   └── diagnostics.cppm          # UPDATED: new mandated texts + %1/%2 substitution helper
    ├── data_type.cppm / data_type.cpp            # UPDATED: values-are-comparable flag stored at construction
    ├── primitive_type.cppm           # Existing (unchanged)
    ├── composite_type.cppm           # Existing (unchanged)
    ├── data_type_category.cppm / data_type_category.cpp  # UPDATED: values-are-comparable flag
    ├── primitive_types/
    │   ├── integer_type.cppm/.cpp    # UPDATED: comparable=true; static kTypeId
    │   ├── float_type.cppm/.cpp      # UPDATED: comparable=true; static kTypeId
    │   ├── string_type.cppm/.cpp     # UPDATED: comparable=true; static kTypeId
    │   ├── boolean_type.cppm/.cpp    # NEW: module data.boolean_type — BooleanType + predefined boolean()
    │   ├── decimal_type.cppm/.cpp    # NEW: module data.decimal_type — DecimalType + predefined decimal()
    │   ├── date_type.cppm/.cpp       # NEW: module data.date_type — DateType + predefined date()
    │   ├── time_type.cppm/.cpp       # NEW: module data.time_type — TimeType + predefined time/local/zoned
    │   ├── date_time_type.cppm/.cpp  # NEW: module data.date_time_type — DateTimeType + predefined forms
    │   └── duration_type.cppm/.cpp   # NEW: module data.duration_type — DurationType, unit group + resolution enums, predefined forms
    ├── composite_types/
    │   ├── list_type.cppm/.cpp       # UPDATED: comparable=true; static kTypeId
    │   ├── sequence_type.cppm/.cpp   # UPDATED: comparable=false; static kTypeId
    │   ├── set_type.cppm/.cpp        # NEW: module data.set_type — SetType + predefined set/ordered/unordered
    │   └── map_type.cppm/.cpp        # NEW: module data.map_type — MapType + predefined map/ordered/unordered
    └── categories/
        ├── numeric_category.cppm/.cpp       # UPDATED: members {Integer, Float, Decimal}; comparable=true
        ├── collection_category.cppm/.cpp    # UPDATED: members {List, Set, Map}; Map constraint checks value type; conditional comparability
        └── sequenceable_category.cppm/.cpp  # UPDATED: members {List, Sequence, Set, Map}; comparable=false
tests/
├── CMakeLists.txt                    # UPDATED: add new test sources
└── unit/
    ├── type_identity_tests.cpp       # UPDATED: 16 identifiers and stable names (FR-002, SC-001)
    ├── type_level_tests.cpp          # UPDATED: level matrix for new types (FR-007, FR-010, FR-012, FR-015, FR-018)
    ├── integer_type_tests.cpp        # Existing regression (FR-001)
    ├── float_type_tests.cpp          # Existing regression (FR-001)
    ├── string_type_tests.cpp         # Existing regression (FR-001)
    ├── list_type_tests.cpp           # Existing regression (FR-001)
    ├── sequence_type_tests.cpp       # Existing regression (FR-001)
    ├── category_tests.cpp            # UPDATED: expanded membership + Map value-type constraint (FR-020, FR-021, FR-023)
    ├── compatibility_tests.cpp       # UPDATED: cross-kind rules incl. new kinds
    ├── predefined_types_tests.cpp    # UPDATED: 18 new predefined forms (FR-022)
    ├── type_as_tests.cpp             # NEW: as<T>() match/mismatch for every kind (FR-003, SC-006)
    ├── values_comparable_tests.cpp   # NEW: comparability matrix for all types and categories (FR-004, FR-005, SC-004)
    ├── boolean_type_tests.cpp        # NEW: FR-006
    ├── decimal_type_tests.cpp        # NEW: FR-007, FR-008 incl. precision 1/65/66 bounds
    ├── date_type_tests.cpp           # NEW: FR-009
    ├── time_type_tests.cpp           # NEW: FR-010
    ├── date_time_type_tests.cpp      # NEW: FR-010
    ├── duration_type_tests.cpp       # NEW: FR-011, FR-012, FR-013 incl. group/resolution matrix
    ├── set_type_tests.cpp            # NEW: FR-014, FR-015, FR-016
    └── map_type_tests.cpp            # NEW: FR-017, FR-018, FR-019
```

**Structure Decision**: Keep the single static library (`src/types/`) with unit tests
(`tests/unit/`). Each new class has exactly one module interface unit (`.cppm`) with
non-trivial definitions in a module implementation unit (`.cpp`) of the same module. The
shared `Ordering` and `TimeMode` enums each get their own small module (like the existing
`data.storage`) because two public types consume each; they are part of the public
interface, so they do not belong in `data.detail`. New mandated diagnostic texts and the
`%1`/`%2` substitution helper go into the internal `data.detail:diagnostics` partition.
Concrete types stay grouped into `primitive_types/`, `composite_types/`, and `categories/`
folders by base type, and every predefined/prebuilt constant is exported from its concrete
type module as an accessor function returning `std::shared_ptr<const Type>`.

## Complexity Tracking

> **Fill ONLY if Constitution Check has violations that must be justified**

No constitution violations; table intentionally empty.
