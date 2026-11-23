# Quickstart: Phase 3 Type System Refinements

**Branch**: `004-phase3-type-refinements` | **Date**: 2026-11-20 | **Spec**: [spec.md](./spec.md)

API shapes are specified in [contracts/phase3-type-api.md](./contracts/phase3-type-api.md).
Entity and mapping rules are in [data-model.md](./data-model.md).

## Prerequisites

- Windows with Visual Studio 2022 17.10+ and the MSVC v143 toolset
- CMake 3.28+ and Ninja
- Visual Studio Code with the CMake Tools extension, or a VS Developer PowerShell
- Network access on first configure for GoogleTest v1.15.2

## Configure, build, and test

From the repository root in a VS Developer PowerShell:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug --output-on-failure
```

The corresponding VS Code workflow is: select `windows-debug`, run **CMake: Build**,
then **CMake: Run Tests**.

## Validation scenarios

### 1. Concrete factory and predefined handles

```powershell
ctest --preset windows-debug -R "factory_result|predefined_types"
```

Expected:

- every factory and predefined accessor has the concrete `shared_ptr<const K>` type;
- concrete properties are available without `as<T>()`;
- every result still binds where `std::shared_ptr<const Type>` is required;
- existing predefined identities, levels, and descriptions are unchanged.

### 2. Hierarchy and narrowing

```powershell
ctest --preset windows-debug -R "type_hierarchy|type_as"
```

Expected:

- all 16 concrete kinds narrow successfully from a `Type` handle;
- valid intermediate narrowing succeeds for `DataType`, `PrimitiveType`,
  `CompositeType`, and `DataTypeCategory`;
- invalid concrete and cross-branch narrowing throws the exact both-kinds-named
  diagnostic;
- a narrowed handle remains usable after the original handle and all peers are
  released.

### 3. Accessor identifier mapping

```powershell
ctest --preset windows-debug -R accessor_id
```

Expected:

- every Access-level concrete data type reports exactly the mapping in the data model;
- String reports ByteString or Utf8String according to encoding;
- Duration reports the identifier matching its unit group;
- every Compare-level data type and every category reports no identifier.

### 4. Common cache behavior

```powershell
ctest --preset windows-debug -R description_cache
```

Expected:

- repeated calls return the exact Phase 2 text;
- concurrent first calls complete without races and return identical complete text;
- the one cache owned by `Type` is reused for the complete object lifetime.

### 5. Full Phase 2 regression

```powershell
ctest --preset windows-debug -R "type_identity|type_level|compatibility|values_comparable|category"
ctest --preset windows-debug --output-on-failure
```

Expected: all identity, levels, properties, descriptions, compatibility, comparability,
validation, and predefined behavior remain unchanged except for the required handle
shapes.

## Success check

Phase 3 is valid when the full CTest run reports 100% passing tests, all compile-time
return-type assertions succeed, and no external behavior differs from Phase 2 outside
the documented concrete-handle and `as<T>()` changes.

