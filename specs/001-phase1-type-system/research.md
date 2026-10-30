# Research: C++23 Type System Modules

## Decisions

### C++23 and named-module toolchain

- **Decision**: Require CMake 3.28 or newer and a compiler with C++23 mode and CMake-compatible named-module dependency scanning. The supported baseline is MSVC 17.4+, Clang 16+, or GCC 14+, with a build-time check that the chosen compiler supports the required language mode and module scanning.
- **Rationale**: CMake 3.28 introduced stable `FILE_SET CXX_MODULES` support. The cited compiler versions are reported to provide the P1689 dependency scanning needed for CMake module builds. Actual compiler and CMake combinations must be exercised in CI because compiler module support evolves.
- **Alternatives considered**: Header-only interfaces would avoid module scanning but conflict with the project requirement to prefer modules. Earlier CMake/compiler combinations lack the same supported module dependency workflow.
- **Sources**: [CMake C++ modules manual](https://cmake.org/cmake/help/latest/manual/cmake-cxxmodules.7.html), [Kitware: Import CMake, the experiment is over](https://www.kitware.com/import-cmake-the-experiment-is-over/), [Clang standard C++ modules](https://clang.llvm.org/docs/StandardCPlusPlusModules.html), [MSVC modules overview](https://learn.microsoft.com/en-us/cpp/cpp/modules-cpp).

### CMake generator and module interfaces

- **Decision**: Use Ninja as the default CMake generator for Visual Studio Code and permit the Visual Studio generator on Windows. Use CMake `FILE_SET CXX_MODULES` and `.cppm` interface files. Do not support Makefile generators for targets containing named modules.
- **Rationale**: Module dependencies require scanning before compilation. Ninja and Visual Studio generators support this dynamic dependency order; static Makefile generators do not. `.cppm` provides a single cross-compiler extension convention, while MSVC's default `.ixx` remains available if a future toolchain requirement warrants changing the convention.
- **Alternatives considered**: Use `.ixx` for MSVC-only development, or use a Makefile generator. The former couples source naming to one compiler; the latter cannot reliably express module scanning dependencies.
- **Sources**: [Kitware: C++20 modules in CMake](https://www.kitware.com/import-cmake-c20-modules/), [CMake C++ modules manual](https://cmake.org/cmake/help/latest/manual/cmake-cxxmodules.7.html), [MSVC modules overview](https://learn.microsoft.com/en-us/cpp/cpp/modules-cpp).

### Standard-library use

- **Decision**: Do not use `import std`. Include standard-library headers textually in a global module fragment or implementation unit as needed; keep those includes out of exported declarations where possible.
- **Rationale**: CMake's `import std` integration has been experimental and dependent on version-specific configuration and compiler/library combinations. The explicit project constraint also forbids it.
- **Alternatives considered**: Importing the standard library would reduce textual includes, but conflicts with the instruction and introduces unnecessary toolchain fragility.
- **Sources**: [Kitware: Import std in CMake 3.30](https://www.kitware.com/import-std-in-cmake-3-30/), [Clang standard C++ modules](https://clang.llvm.org/docs/StandardCPlusPlusModules.html).

### Google Test, CTest, and Visual Studio Code support

- **Decision**: Write tests with Google Test, link test executables to `GTest::gtest_main`, discover cases with CMake's `gtest_discover_tests`, and run them through CTest. Acquire Google Test with CMake FetchContent at a pinned upstream commit. Test translation units may import project modules; include Google Test through its conventional headers rather than importing it as a module. Validate configure, build, and test from the command line and Visual Studio Code's CMake Tools workflow.
- **Rationale**: Google Test's official CMake quickstart uses FetchContent, the `GTest::gtest_main` target, and `gtest_discover_tests`. This integrates Google Test with CTest without adding a separate module-build requirement for the testing framework. Treat editor IntelliSense for module symbols as a toolchain-specific check, not a guaranteed feature.
- **Alternatives considered**: Use another test framework, rely on CTest without Google Test, or import the framework as a module. These either conflict with the supplied project constraint or add avoidable toolchain uncertainty.
- **Sources**: [Google Test CMake quickstart](https://google.github.io/googletest/quickstart-cmake.html), [CMake GoogleTest module](https://cmake.org/cmake/help/latest/module/GoogleTest.html), [MSVC modules overview](https://learn.microsoft.com/en-us/cpp/cpp/modules-cpp), [CMake C++ modules manual](https://cmake.org/cmake/help/latest/manual/cmake-cxxmodules.7.html).

## Implementation Checks

- Verify selected compiler versions and CMake module scanning in CI before relying on the proposed baseline.
- Use `CMAKE_CXX_STANDARD 23` and disable compiler extensions.
- Keep module mapping and BMI internals under CMake/toolchain control; do not hardcode unstable implementation details.
- Confirm VS Code IntelliSense behavior using the selected compiler, CMake Tools, and configured build before treating it as supported.
