# Quickstart: Phase 2 Type Usability and Expansion

**Branch**: `004-phase2-type-enhancements` | **Date**: 2026-11-16 | **Spec**: [spec.md](./spec.md)

This guide validates the Phase 2 feature end to end. API details live in
[contracts/phase2-type-api.md](./contracts/phase2-type-api.md); behavior rules live in
[data-model.md](./data-model.md).

## Prerequisites

- Windows with Visual Studio 2022 17.10+ (MSVC v143 toolset) and Ninja
- CMake 3.28+ (first-class C++23 named-module support)
- Visual Studio Code with the CMake Tools extension (or a VS 2022 Developer PowerShell)
- Network access on first configure (GoogleTest v1.15.2 via `FetchContent`)

## Configure, build, and test

Run from the repository root in a VS 2022 Developer PowerShell (so `cl` is on `PATH`):

```powershell
cmake --preset windows-debug          # configure (Ninja, Debug, module scanning on)
cmake --build --preset windows-debug  # build data_library and data_library_tests
ctest --preset windows-debug          # run the full suite; expect 100% pass
```

In VS Code, select the `windows-debug` preset in CMake Tools and use
**CMake: Build** and **CMake: Run Tests** instead.

## Validation scenarios

Each scenario maps to spec success criteria and is covered by the unit tests listed in
[plan.md](./plan.md) → Project Structure → `tests/unit/`.

### 1. Phase 1 behavior is preserved (SC-002)

Run the existing regression suites unchanged:

```powershell
ctest --preset windows-debug -R "integer|float|string|list|sequence"
```

Expected: all pass with no source changes to the tests' assertions on identity,
descriptions, levels, predefined forms, or compatibility results.

### 2. Sixteen stable identifiers (SC-001)

```powershell
ctest --preset windows-debug -R type_identity
```

Expected: `type_id_name` returns the exact label for all 16 identifiers, in the mandated
order Boolean … Sequenceable.

### 3. New primitive types (SC-003)

```powershell
ctest --preset windows-debug -R "boolean|decimal|date|time|duration"
```

Expected: valid definitions report the documented properties and levels; invalid Decimal
(precision 0/66, scale > precision, scale without precision) and Duration (resolution
without group, group-incompatible resolution) definitions throw `std::invalid_argument`
with the exact mandated texts; Time/DateTime mode and Duration group/resolution
compatibility decisions match the data model, including equal-or-finer resolution.

### 4. New composite types (SC-003)

```powershell
ctest --preset windows-debug -R "set_type|map_type"
```

Expected: constraint-presence compatibility rules hold; ordered Set/Map with
non-comparable element/key types are rejected with the exact diagnostics; levels follow
the all-constraints-specified rules; the predefined unconstrained/ordered/unordered forms
have exactly the documented properties.

### 5. Type inspection and comparability (SC-004, SC-006)

```powershell
ctest --preset windows-debug -R "type_as|values_comparable"
```

Expected: `as<T>()` returns the contained concrete content for every matching kind and
throws "Type object's type is [actual], not [requested]." on mismatches;
`values_comparable()` matches the full matrix for all 13 concrete types and 3 categories.

### 6. Expanded categories (SC-005)

```powershell
ctest --preset windows-debug -R "category|compatibility|predefined"
```

Expected: Numeric = {Integer, Float, Decimal}, Collection = {List, Set, Map},
Sequenceable = {List, Sequence, Set, Map}; constrained categories check List/Sequence/Set
element types and the Map value type; all 38 predefined accessors (20 existing + 18 new)
return their documented forms.

## Success check

The feature is validated when `ctest --preset windows-debug` reports 100% tests passed
and every scenario above matches its expected outcome.
