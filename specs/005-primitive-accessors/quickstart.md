# Quickstart: Phase 4 Primitive Value Accessors

**Branch**: `005-primitive-accessors` | **Date**: 2026-12-10

The API is specified in [contracts/primitive-accessor-api.md](./contracts/primitive-accessor-api.md).
Entities and ownership rules are in [data-model.md](./data-model.md).

## Prerequisites

- Windows with Visual Studio 2022 17.10+ and the MSVC v143 toolset
- CMake 3.28+ and Ninja
- Visual Studio Code with the CMake Tools extension, or a VS Developer PowerShell
- Network access on first configure for GoogleTest v1.15.2

## Configure, build, and test

From the repository root:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug --output-on-failure
```

The VS Code workflow is: select `windows-debug`, run **CMake: Build**, then
**CMake: Run Tests**.

## Validation scenarios

### 1. Refined accessor identifiers

```powershell
ctest --preset windows-debug -R accessor_id
```

Expected:

- the complete enum order contains `Int`, `UInt`, `ZonedTime`, and `ZonedDateTime`
  at the specified positions;
- signed and unsigned Access-level integer types select distinct members;
- local and zoned time/date-time types select distinct members;
- Compare-level types and categories still have no identifier;
- all other Phase 3 identifier mappings remain unchanged.

### 2. Embedded numeric access

```powershell
ctest --preset windows-debug -R "(int_accessor|uint_accessor|float_accessor)"
```

Expected:

- direct 64-bit construction uses `int64()`, `uint64()`, or `float64()`;
- valid reads, sets, assignments, and all six comparisons follow represented values;
- no provider interaction occurs;
- boundary values are accepted and out-of-range values are rejected;
- NaN and both infinities are rejected by `Float`;
- rejected local updates leave the previous value unchanged.

### 3. Provider-backed access

Run the same focused accessor expression after enabling provider-backed cases.

Expected:

- each valid `get` and `set` reaches the matching adaptor exactly once;
- the adaptor receives the exact associated immutable type and requested value;
- type-level, signedness, and null-adaptor construction failures occur before an
  unusable accessor can be observed;
- range and read-only rejection produces zero provider update calls;
- provider exceptions reach the caller unchanged.

### 4. Read-only and ownership behavior

```powershell
ctest --preset windows-debug -R "accessor_contract|_accessor"
```

Expected:

- `set_read_only()` is permanent and repeated calls are harmless;
- set and copy assignment into a read-only value throw the exact common diagnostic;
- copy construction from either mode creates an independent mutable embedded snapshot;
- move construction preserves read-only state and transfers adaptor ownership;
- embedded/provider assignment retains destination type and storage mode;
- move assignment is unavailable at compile time.

### 5. Existing type regression

```powershell
ctest --preset windows-debug -R "type_identity|type_level|type_hierarchy|compatibility|predefined_types"
ctest --preset windows-debug --output-on-failure
```

Expected: all identity, hierarchy, description, compatibility, predefined type,
property, and prior accessor mapping checks pass except for the explicitly refined
identifier members.

## Success check

Phase 4 is valid when all focused cases pass, the full CTest run reports 100%
passing tests, every compile-time ownership restriction is enforced, and no behavior
outside the documented identifier and accessor additions changes.
