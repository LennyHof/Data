# Quickstart: Provider String Accessors

## Prerequisites

- A C++23 compiler with named-module support.
- CMake 3.28 or later.
- Visual Studio Code with the repository's CMake integration.
- Network access only for the first Google Test `FetchContent` download.

## Configure, Build, and Test

From the repository root:

```powershell
cmake -S . -B out/build
cmake --build out/build --config Debug
ctest --test-dir out/build -C Debug --output-on-failure
```

If VS Code has already configured a build directory, use the CMake Tools
build target and CTest command in the active preset instead.

## Validation Scenarios

### 1. Default ByteString round trip

1. Construct a Byte `StringType` with each supported storage mode.
2. Construct `ByteString` with only the type.
3. Verify the exact type and `AccessorId::ByteString`.
4. Verify Fixed Size starts at its configured length; capacity modes reserve
   their configured amount where observable; Variable Size starts empty.
5. Set and read empty data, embedded null data, and non-text bytes.
6. Verify equality and all ordering operations use the current value.

Expected: Every valid view round-trips exactly. A Fixed Size or Fixed Capacity
value over the boundary is rejected before storage changes.

### 2. Default UTF-8 round trip

1. Construct UTF-8 string types with Fixed Capacity, Initial Capacity, and
   Variable Size.
2. Construct `Utf8String` with each type.
3. Set and read ASCII, empty, embedded null, and multi-code-unit views.
4. Attempt one code unit above Fixed Capacity.

Expected: Exact UTF-8 code units round-trip. Only Fixed Capacity rejects an
over-bound value, and no conversion or sequence validation occurs.

### 3. Custom provider delegation

1. Implement a test `Provider` returning counting byte and UTF-8 adaptors.
2. Request both adaptor kinds.
3. Construct each accessor from the returned exclusive owner and exact type.
4. Read once and perform one valid update.
5. Configure the adaptor to throw during reads and writes in separate tests.

Expected: Every accepted operation delegates exactly once with the exact type.
Provider, read, and update failures emerge unchanged. Invalid updates do not
reach the adaptor.

### 4. Constructor, copy, and move contracts

1. Test null, compare-level, wrong-encoding, and null-adaptor construction.
2. Copy a custom-provider-backed accessor and verify a mutable independent
   snapshot.
3. Move an accessor with read-only state and counting adaptor ownership.
4. Self-assign and copy-assign to mutable and read-only destinations.

Expected: Constructor diagnostics match the public contract. Copies do not
retain the external provider object. Moves perform no delegated reads. Move
assignment is unavailable.

### 5. Value type mapping and direct construction

1. Verify `data_type_for<std::string_view>()` and
   `data_type_for<std::u8string_view>()`.
2. Construct `Value` directly from byte and UTF-8 views.
3. Inspect `data_type()`, `as<ByteString>()`, and `as<Utf8String>()`.
4. Construct a `Value` from every supported access-level string storage mode.

Expected: Each `Value` contains the matching accessor and exact supplied or
predefined type. Direct views are copied into independent default storage.

### 6. Value ownership and mismatch behavior

1. Copy and move string `Value` objects.
2. Copy-assign matching string kinds with different type descriptors.
3. Request unlike `as` kinds and assign unlike accessor kinds.
4. Assign to a read-only contained accessor and verify the prior value remains.

Expected: Copies are independent. Moves transfer ownership. Matching assignment
retains destination type and owner. All mismatches reject before provider access.

### 7. Regression gate

Run the complete CTest suite. Verify existing numeric accessors, data types,
compatibility, descriptions, predefined types, ordering, and read-only tests
remain successful.

Expected: All existing and new tests pass with no unsupported feature added.
