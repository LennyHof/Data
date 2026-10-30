# Implementation Plan: Phase 1 Data Type System

**Branch**: `001-phase1-type-system` | **Date**: 2026-10-29 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `specs/001-phase1-type-system/spec.md` and implementation constraints in `SDDInput/Phase1PlanCpp.md`.

## Summary

Implement immutable descriptions for the five concrete types and three categories in the specification, with validation, Access/Compare levels, and deterministic compatibility checks and explanations. Use C++23 named modules, one module per class, CMake 3.28 or newer, Google Test registered with CTest, and Visual Studio Code. Keep concrete primitive, composite, and category modules in separate folders. Use concepts for applicable generic constraints; do not use `import std`. Standard-library headers remain textually included in global module fragments or implementation units. This phase does not implement runtime values, storage allocation, schemas, or variables.

## Technical Context

**Language/Version**: C++23 (`CXX_STANDARD 23`, extensions disabled)

**Primary Dependencies**: CMake 3.28+; Google Test (fetched at a pinned upstream commit through CMake FetchContent); CTest. No runtime library dependencies are required. Named-module support requires a module-aware compiler and generator.

**Storage**: N/A; the feature describes types and does not persist runtime data.

**Testing**: Google Test test cases registered with CTest, covering construction/validation, type levels, compatibility, explanations, nested types, and immutability.

**Target Platform**: Visual Studio Code with CMake Tools. Support MSVC 17.4+, Clang 16+, and GCC 14+ subject to C++23 and CMake module-scanning checks. Use Ninja as the default generator; the Visual Studio generator is also supported on Windows. Makefile generators are not supported for module targets.

**Project Type**: C++ library.

**Performance Goals**: No performance target is specified. Compatibility checks must remain deterministic and terminate for finite nested type descriptions.

**Constraints**: Use C++23 named modules rather than project header interfaces; each class has its own module. Place concrete primitive, composite, and category modules in folders named for those bases. Use concepts where they express applicable generic requirements. Do not import `std`. Document public API with Doxygen. Do not create a `phase1` folder. Module interface file extension: `.cppm` for cross-compiler consistency. VS Code module IntelliSense fidelity must be verified for the selected toolchain and treated as best-effort until verified. Include Google Test conventionally in test translation units; do not require test framework modules.

**Scale/Scope**: Five concrete data types and three categories; no runtime values or allocation behavior.

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

| Principle | Gate | Plan |
|---|---|---|
| Data Integrity First | Reject invalid descriptions and preserve specified semantics. | Pass: validate before publishing immutable descriptions; test exact required error messages and compatibility rules. |
| Reproducible Workflows | Record build inputs and make validation repeatable. | Pass: pin CMake minimum, C++ standard, generator constraints, and provide CMake/CTest commands. |
| Validation Before Delivery | Include proportionate automated checks. | Pass: CTest tests cover every type/category rule and specification success criterion. |
| Privacy and Least Privilege | Avoid unnecessary sensitive data access or disclosure. | Pass: the feature has no external data access or secrets. |
| Simplicity and Traceability | Use the simplest design that meets requirements and record material decisions. | Pass: no runtime storage, external runtime dependencies, or additional project layers are introduced; decisions are in `research.md` and this plan. |

**Post-design gate**: Pass. The proposed design remains within the feature scope and constitution. No exceptions or complexity justifications are required.

## Project Structure

### Documentation (this feature)

```text
specs/001-phase1-type-system/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   └── type-system-api.md
└── tasks.md                 # Created during Phase 2, not by planning
```

### Source Code (repository root)

```text
CMakeLists.txt
CMakePresets.json             # Configure a VS Code-friendly Ninja build
src/
└── type/
    ├── Type.cppm             # Shared type interface
    ├── compatibility.cppm    # Compatibility checks and explanations
    ├── properties/           # One module per shared property class/type
    ├── primitive/
    │   ├── IntegerType.cppm  # One module per concrete class
    │   ├── FloatType.cppm
    │   └── StringType.cppm
    ├── composite/
    │   ├── ListType.cppm
    │   └── SequenceType.cppm
    └── category/
        ├── NumericCategory.cppm
        ├── CollectionCategory.cppm
        └── SequenceableCategory.cppm
tests/
├── CMakeLists.txt
└── unit/                     # Google Test cases, discovered by CTest
```

**Structure Decision**: Use a single library project at repository root. Export each class from its own `.cppm` module and group concrete classes in `primitive`, `composite`, and `category` folders. Shared properties and compatibility behavior live in their own focused modules. Keep Google Test sources separate from exported library code, and register the cases with CTest. This tree intentionally contains no `phase1` directory.

## Complexity Tracking

No constitution violations.
