# Quickstart: Phase 1 Type System

**Branch**: `002-phase1-type-system` | **Plan**: [plan.md](./plan.md) | **Contracts**: [contracts/type-system-api.md](./contracts/type-system-api.md)

This guide validates the type system end-to-end: configure, build, run the automated test
suite, and spot-check the key behaviors from the spec.

## Prerequisites

- Windows with Visual Studio 2022 17.10 or later (MSVC v143 toolset — required for C++23
  named modules)
- CMake 3.28 or later
- Ninja (bundled with VS 2022) or the Visual Studio generator
- Visual Studio Code with the CMake Tools extension (optional, for IDE workflow)
- Internet access on first configure (GoogleTest is fetched via `FetchContent` at a pinned tag)

## Setup and build

From the repository root (`D:\SDD\Data`):

```powershell
# Configure (uses the windows-debug preset from CMakePresets.json)
cmake --preset windows-debug

# Build the library and tests
cmake --build --preset windows-debug
```

Expected outcome: configure and build succeed with no warnings-as-errors; module interface
units and internal partitions (`.cppm`) plus module implementation units (`.cpp`) under
`src/types/` compile into the `data_library` static library.

## Run the automated validation

```powershell
ctest --preset windows-debug --output-on-failure
```

Expected outcome: all tests pass. The suite covers each functional requirement group (see
[plan.md](./plan.md) → tests layout), including:

| Validation scenario | Spec reference | Expected result |
|---------------------|----------------|-----------------|
| All eight supported identifiers expose stable type ID names (via `type_id_name`) in primitive → composite → category order | FR-002, FR-003, SC-001 | names match the table in [contracts/type-system-api.md](./contracts/type-system-api.md) |
| Integer with signed encoding + 32-bit storage | FR-009, FR-022 | level is Access; description shows both properties |
| Integer with no properties | FR-009, FR-021 | level is Compare; description shows `None` for encoding and storage |
| Repeated description requests for the same data type or category | FR-005 | the first request initializes the description; later requests return the same cached description |
| Provided int32 vs required int64 (same encoding) | FR-009 | compatible (provided storage ≤ required) |
| Provided int64 vs required int32 | FR-009 | incompatible; detailed check names both types and the storage property |
| UTF-8 string with FixedSize storage | FR-012 | rejected with `Fixed-sized storage is unavailable for UTF-8 strings` |
| List storage without element type | FR-017 | rejected with `List storage is specified, but not element type` |
| Storage with a zero value, a sized mode without a value, or Variable Size with a value | FR-029 | rejected with the exact mode-specific diagnostic |
| A rejected definition produces no type and leaves existing types unchanged | FR-030 | no observable partial type |
| List vs List with compatible elements but different storage mode or size/capacity value | FR-016, clarification 2026-11-04 | incompatible |
| Nested list-of-list element comparison | FR-016 | recurses into element types |
| Provided Integer vs required Numeric category | FR-024, FR-007 | compatible |
| Provided Numeric category vs required Integer | FR-007 | incompatible |
| Provided Collection vs required Sequenceable | FR-027 | compatible (member subset); reverse is incompatible |
| Required Collection with element constraint vs provided List without element type | FR-025, clarification 2026-11-04 | incompatible |
| Required Sequenceable with element constraint vs provided concrete List with compatible element | FR-026, clarification 2026-11-04 | compatible |
| Failed nested comparison detailed check | FR-006, clarification 2026-11-04 | details report the first incompatibility at its nested position |
| Sequence with Compare-level element | FR-023 | sequence level is Compare |
| Full type-level decision matrix: complete, partial, category-containing, and nested types | FR-021..023, FR-028 | levels match the per-kind rules in `tests/unit/type_level_tests.cpp` |
| Predefined types (e.g., unsigned 16-bit integer, UTF-8/VariableSize string) | FR-013 | properties match the predefined forms |

## Manual smoke check (optional)

A minimal consumer translation unit demonstrates the public contract:

```cpp
import data.integer_type; // factories and predefined Integer accessors

// Factories return std::shared_ptr<const data::Type>.
// Provided int32 must satisfy a required int64.
auto provided = data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B32);
auto required = data::make_integer(data::IntegerEncoding::Signed, data::IntegerStorage::B64);
assert(provided->is_compatible_with(*required));
assert(!required->is_compatible_with(*provided));
```

Expected outcome: compiles via `import` of the library modules and both assertions hold.

## Troubleshooting

- **Modules not found / scanning errors**: confirm CMake ≥ 3.28 and that the generator is
  Ninja or Visual Studio (other generators do not support module scanning).
- **`import std` errors**: the codebase intentionally does not use `import std`; standard
  headers are included in each module's global module fragment.
- **GoogleTest download fails**: the first configure needs network access; subsequent builds
  use the FetchContent cache.
