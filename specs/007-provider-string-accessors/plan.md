# Implementation Plan: Provider String Accessors

**Branch**: `007-provider-string-accessors` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `/specs/007-provider-string-accessors/spec.md`

## Summary

Add provider-backed `ByteString` and `Utf8String` accessors, abstract adaptor
factories, a stateless default provider, and temporary byte and UTF-8 stores.
Extend C++ string-view type mapping and `Value` dispatch while preserving the
existing numeric behavior, read-only rules, diagnostics, ownership semantics,
and C++23 module organization.

## Technical Context

**Language/Version**: C++23

**Primary Dependencies**: CMake 3.28+ module support and Google Test 1.15.2

**Storage**: Library-owned `std::string` or `std::u8string` for default adaptors;
external storage supplied through adaptors

**Testing**: Google Test executables registered with CTest

**Target Platform**: Portable C++23 library, developed and tested with Visual Studio Code

**Project Type**: Single static library with unit and integration-style contract tests

**Performance Goals**: No new broad performance target; string updates, reads,
and comparisons remain linear in the current value length

**Constraints**: Do not import `std`; use named modules in `.cppm` files; place
non-trivial definitions in `.cpp` implementation units; one class per module;
preserve exact bytes; perform no transcoding, validation, normalization, or
locale-dependent behavior

**Scale/Scope**: Two string accessor kinds, two adaptor interfaces, one provider
factory, one stateless default provider, two default adaptor implementations,
and integration into the existing `Value` and type-mapping surfaces

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

### Pre-design gate

- **Data Integrity First — PASS**: Types, encodings, levels, and storage limits
  are validated before delegation. Overflow leaves existing values unchanged.
- **Reproducible Workflows — PASS**: The default path is deterministic and the
  validation guide uses the repository's CMake and CTest workflow.
- **Validation Before Delivery — PASS**: Tests cover valid boundaries, invalid
  boundaries, ownership, copy/move behavior, delegation counts, exact data,
  diagnostics, and regressions.
- **Privacy and Least Privilege — PASS**: The feature has no new persistence,
  credential, network, or logging behavior.
- **Simplicity and Traceability — PASS**: Existing accessor conventions are
  extended directly. Research records provider, lifetime, storage, and module
  decisions. Doxygen documents public APIs without specification references.

No exceptions are required.

## Project Structure

### Documentation (this feature)

```text
specs/007-provider-string-accessors/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   └── public-api.md
└── tasks.md
```

### Source Code (repository root)

```text
src/
├── provider/
│   ├── provider.cppm
│   ├── default_provider.cppm
│   ├── default_provider.cpp
│   ├── adaptors/
│   │   └── primitive_adaptors/
│   │       ├── byte_string_adaptor.cppm
│   │       └── utf8_string_adaptor.cppm
│   └── default_provider_adaptors/
│       ├── default_byte_string_adaptor.cppm
│       ├── default_byte_string_adaptor.cpp
│       ├── default_utf8_string_adaptor.cppm
│       └── default_utf8_string_adaptor.cpp
├── types/
│   └── data_type_for.cppm
└── values/
    ├── primitives/
    │   ├── byte_string.cppm
    │   ├── byte_string.cpp
    │   ├── utf8_string.cppm
    │   └── utf8_string.cpp
    ├── value.cppm
    └── value.cpp

tests/unit/
├── provider_tests.cpp
├── default_provider_tests.cpp
├── byte_string_accessor_tests.cpp
├── utf8_string_accessor_tests.cpp
├── data_type_for_tests.cpp
└── value_tests.cpp
```

**Structure Decision**: Extend the existing single static-library layout. Provider
contracts and implementations live under `src/provider`. Default provider
adaptor implementations live in `src/provider/default_provider_adaptors`,
beside `default_provider.cppm`. Public adaptor interfaces remain under
`src/provider/adaptors/primitive_adaptors`. String accessors remain concrete
primitive value modules under `src/values/primitives`. Existing `data_type_for`
and `Value` modules are edited in place. Each public class has its own module,
and non-trivial definitions use matching implementation units. The CMake source
lists are updated in `src/CMakeLists.txt` and `tests/CMakeLists.txt`.

## Phase 0: Research Summary

See [research.md](./research.md). The feature and C++ plan inputs resolve all
technical choices for the language, module layout, provider ownership, storage
semantics, default provider model, and validation workflow.

## Phase 1: Design Summary

- [data-model.md](./data-model.md) defines provider, adaptor, accessor, and
  temporary-store state and transitions.
- [contracts/public-api.md](./contracts/public-api.md) defines exported
  interfaces, constructors, operations, ownership, diagnostics, and
  delegation guarantees.
- [quickstart.md](./quickstart.md) provides build and end-to-end validation
  scenarios.

### Post-design Constitution Check

- **Data Integrity First — PASS**: Design separates validation in accessors
  from storage delegation and retains exact type and bytes.
- **Reproducible Workflows — PASS**: Build, test, and validation inputs are
  recorded; default provider state is stateless.
- **Validation Before Delivery — PASS**: Contract and quickstart scenarios map
  to all required success criteria and preserve regression coverage.
- **Privacy and Least Privilege — PASS**: No extra data exposure or external
  dependency is introduced.
- **Simplicity and Traceability — PASS**: No extra abstraction is added beyond
  the provider and adaptor extension boundaries required by the feature.

## Complexity Tracking

No Constitution violations require justification.
