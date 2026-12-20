# Quickstart: Phase 5 Typed Values

**Branch**: `006-typed-values` | **Date**: 2026-12-18

The API is specified in [contracts/typed-value-api.md](./contracts/typed-value-api.md).
Entities, ownership, and state transitions are in [data-model.md](./data-model.md).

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

The Visual Studio Code workflow is to select `windows-debug`, run
**CMake: Build**, and then **CMake: Run Tests**.

## Validation scenarios

### 1. Exact C++ mappings

```powershell
ctest --preset windows-debug -R data_type_for
```

Expected:

- each of the ten supported fixed-width types returns the exact predefined type;
- signedness and storage width are retained;
- unsupported C++ types do not satisfy `supported_cpp_value`;
- no wider default mapping replaces a narrow mapped type.

### 2. Type-directed accessor construction

```powershell
ctest --preset windows-debug -R "value|_accessor"
```

Expected:

- every supported predefined numeric type creates an exact-type accessor at zero;
- null and Compare-level types use the existing access-level diagnostics;
- wrong integer signedness is rejected before an object becomes usable;
- construction remains embedded and compatible with existing accessor behavior.

### 3. `Value` construction paths

```powershell
ctest --preset windows-debug -R value
```

Expected:

- direct C++ numeric construction selects the exact mapped type and concrete
  accessor;
- boundaries are accepted and values outside the mapped width are rejected;
- NaN and infinities are rejected by the floating accessor;
- moved-in embedded and provider-backed accessors retain state and ownership;
- null, Compare-level, and unsupported-identifier data types fail before a usable
  `Value` exists.

### 4. Copy and move behavior

Use the same focused `value` test expression.

Expected:

- copy construction preserves kind, value, and associated type;
- copied provider-backed values are independent mutable snapshots;
- move construction transfers embedded state or provider ownership without a
  provider read;
- read-only state follows the existing concrete move behavior;
- default construction and move assignment are compile-time unavailable.

### 5. Assignment and narrowing

Use the same focused `value` test expression.

Expected:

- matching-kind assignment retains destination type and storage mode;
- unlike-kind assignment emits the exact diagnostic and performs no source read;
- invalid numeric assignment preserves the destination's previous value;
- read-only rejection occurs before a source provider read;
- mutable `as<T>()` returns a mutable reference and const `as<T>()` returns a
  const reference;
- every unlike-kind request throws the exact required diagnostic.

### 6. Regression and failure propagation

```powershell
ctest --preset windows-debug -R "accessor|type|compatibility|predefined"
ctest --preset windows-debug --output-on-failure
```

Expected:

- all existing type, accessor, provider, range, comparison, and read-only checks
  continue to pass;
- provider get/set exceptions retain their original type and message;
- `Value` performs no retry, translation, or additional provider operation.

## Success check

Phase 5 is valid when all ten mappings, all supported construction and ownership
paths, assignment invariants, exact diagnostics, and const/mutable narrowing
checks pass. The full CTest run must report 100% passing tests, and no prior
data-type or accessor behavior may regress.
