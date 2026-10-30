# Quickstart: Build and Validate

## Prerequisites

- CMake 3.28 or newer.
- Ninja (recommended for Visual Studio Code) or the Visual Studio generator on Windows.
- A compiler with C++23 mode and CMake named-module scanning support: MSVC 17.4+, Clang 16+, or GCC 14+.
- Network access on first configure to fetch the pinned Google Test dependency, unless it is already available in the FetchContent cache.
- Visual Studio Code with the CMake Tools extension for IDE integration.

The toolchain versions above are minimum module-scanning baselines. Confirm the selected compiler/CMake combination in CI before relying on it. Open the repository root in Visual Studio Code; no `phase1` source folder is used.

## Configure, Build, and Test

From PowerShell at the repository root:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

For MSVC with Ninja, run these commands from a Visual Studio Developer PowerShell so `cl.exe` is available. Use a Visual Studio generator instead of Ninja only when building with that generator on Windows.

Expected result: CMake configures the C++23 module targets and Google Test, the build completes without module dependency errors, and CTest discovers and reports all Google Test cases as passed with exit code 0.

## Visual Studio Code

1. Open the repository root.
2. Select the supported compiler kit in CMake Tools and configure with Ninja.
3. Build the configured project and run its CTest tests through CMake Tools.
4. Confirm editor diagnostics and navigation resolve imported project module symbols. If they do not, use the command-line configure/build/test result as the validation baseline and record the editor-tooling limitation.

## Behavior to Verify

The Google Test suite must exercise all five concrete types and all three categories, exact invalid-construction messages, Access/Compare rules, each compatibility rule and its explanation, nested types, and immutable properties. See [data-model.md](./data-model.md) for behavior and [contracts/type-system-api.md](./contracts/type-system-api.md) for the public API contract.
