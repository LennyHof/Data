# Research: Phase 1 Type System

**Branch**: `002-phase1-type-system` | **Date**: 2026-11-06 | **Plan**: [plan.md](./plan.md)

All Technical Context unknowns are resolved below. No NEEDS CLARIFICATION items remain.

## R1. C++23 named modules with CMake and MSVC

- **Decision**: Use named C++ modules (`.cppm` module interface units) built with CMake ≥ 3.28,
  the MSVC v143 toolchain (Visual Studio 2022 17.10 or later), and the Ninja or Visual Studio
  generator. Set `CXX_STANDARD 23`, `CXX_STANDARD_REQUIRED ON`, `CXX_SCAN_FOR_MODULES ON`, and
  add module interfaces through `target_sources(... FILE_SET CXX_MODULES ...)`.
- **Rationale**: CMake 3.28 made `FILE_SET CXX_MODULES` a first-class, non-experimental
  feature, and MSVC has the most complete named-module implementation on Windows, which is the
  target platform. VS Code's CMake Tools extension drives the same presets. The plan
  instructions mandate the `.cppm` extension; CMake treats every file in a `CXX_MODULES` file
  set as a module interface unit regardless of extension and passes the right MSVC flags
  (`/interface /TP`), so `.cppm` works with MSVC even though `.ixx` is its native default.
- **Alternatives considered**:
  - *Header files*: Rejected — plan instructions require preferring modules over headers.
  - *`.ixx` extension*: Rejected — plan instructions mandate `.cppm`; CMake's `CXX_MODULES`
    file set removes any MSVC advantage of `.ixx`.
  - *Clang/GCC toolchains*: Rejected for now — weaker or more fragile named-module + CMake
    support on Windows; MSVC is the documented target.
  - *CMake < 3.28 experimental module API*: Rejected — not reproducible across CMake versions.

## R2. Standard library access without `import std`

- **Decision**: Consume the standard library with `#include` directives placed in the global
  module fragment (`module;` prologue) of each module interface unit.
- **Rationale**: Plan instructions forbid `import std`. Global-module-fragment includes are the
  standard-conforming way to use headers inside named modules and keep standard symbols out of
  the module's exported interface.
- **Alternatives considered**:
  - *`import std;`*: Rejected — explicitly disallowed by the plan instructions.
  - *Header units (`import <optional>;`)*: Rejected — uneven build-system support and no
    benefit over global-module-fragment includes here.

## R3. Error handling for invalid type definitions

- **Decision**: Throwing factory functions. Invalid definitions (FR-012 fixed-size UTF-8
  string; FR-017 list storage without an element type; FR-029 invalid storage values) throw
  `std::invalid_argument` whose `what()` text is exactly the spec-mandated diagnostic:
  - `Fixed-sized storage is unavailable for UTF-8 strings`
  - `List storage is specified, but not element type`
  - `Storage size or capacity must be greater than zero`
  - `Fixed Size storage is specified, but not its size`
  - `Fixed Capacity storage is specified, but not its capacity`
  - `Initial Capacity storage is specified, but not its capacity`
  - `Variable Size storage does not accept a size or capacity value`

  A rejected definition produces no type (FR-030).
- **Rationale**: Constitution Principle I requires invalid input to be rejected, not silently
  repaired. Exceptions keep the construction API simple (Principle V): a successfully created
  `Type` is always valid, so no partially-formed types can exist. `std::invalid_argument` is
  the standard vocabulary type for bad construction arguments.
- **Alternatives considered**:
  - *`std::expected<Type, Error>`*: Workable in C++23 but doubles the API surface for every
    factory and pushes error handling onto every call site; rejected for simplicity.
  - *Error codes / nullable returns*: Rejected — easy to ignore, which violates Principle I.

## R4. Ownership, immutability, and nested element types

- **Decision**: `Type` is immutable and non-copyable: its copy constructor and copy
  assignment operator are deleted. A `Type` owns its single data type or category through
  `std::unique_ptr`, because that content is never shared or copied. Every factory function
  returns `std::shared_ptr<const Type>`, never a `Type` object, and types circulate only as
  shared pointers. Nested element types (List/Sequence elements, category element
  constraints) are held via `std::shared_ptr<const Type>` so types compose recursively,
  share cheaply, and can never mutate after construction. Optional properties use
  `std::optional`.
- **Rationale**: The spec requires that a created type's identity, properties, and level never
  change (US4 scenario 3) and that element comparisons recurse (FR-016). Deleting the copy
  operations enforces the pass-by-shared-pointer convention at compile time and prevents
  accidental slicing or duplication. `std::unique_ptr` content ownership states the
  single-owner relationship directly and avoids reference-count overhead where sharing never
  happens. Shared ownership of const `Type` nodes is the simplest structure that supports
  arbitrary nesting with safe concurrent reads.
- **Alternatives considered**:
  - *Copyable value-type `Type`*: Rejected — the plan instructions require deleted copy
    operations; types always travel as shared pointers.
  - *`std::shared_ptr` for the owned data type/category*: Rejected — the content is never
    shared; unique ownership is simpler and cheaper.
  - *Deep-copying `std::unique_ptr` trees for elements*: Correct but needs hand-written clone
    logic; more code for no behavioral gain.
  - *Factories returning `Type` by value*: Rejected — a non-copyable type would force move
    ceremony on every call site and contradicts the shared-pointer convention.

## R5. Polymorphism and concepts

- **Decision**: Small class hierarchy — `DataType` (abstract) with `PrimitiveType` and
  `CompositeType` bases, and `DataTypeCategory` (abstract) — each concrete class in its own
  module. Concepts constrain generic helpers where applicable, e.g. an `element_bearing`
  concept for types exposing `element_type()` (List, Sequence, Collection, Sequenceable) and a
  `type_describable` concept for anything providing `describe()`/`level()`.
- **Rationale**: The compatibility rules are kind-specific double dispatch over a closed set of
  kinds; virtual functions on a shallow hierarchy express this directly. Concepts are applied
  where genuinely useful (shared element-type handling, description formatting) per the plan
  instruction "use concepts whenever applicable" without forcing templates everywhere.
- **Alternatives considered**:
  - *Pure `std::variant` + `std::visit`*: Viable for a closed set, but spreads each kind's
    rules across visitor lambdas and fights the one-class-per-module organization.
  - *CRTP-only static polymorphism*: Rejected — heterogeneous nesting requires a runtime
    common base anyway.

## R6. Test framework

- **Decision**: GoogleTest (pinned release tag, e.g. `v1.15.2`) fetched with CMake
  `FetchContent`, registered with CTest via `gtest_discover_tests`. Tests are ordinary `.cpp`
  translation units that `import` the library's modules.
- **Rationale**: GoogleTest works well with MSVC and CMake on Windows, integrates with VS
  Code's Test Explorer through CTest, and a pinned tag keeps builds reproducible
  (Principle II). Test code may freely `#include` GoogleTest headers; the no-header preference
  applies to the library's own code.
- **Alternatives considered**:
  - *Catch2*: Comparable; GoogleTest chosen for stronger MSVC/CTest discovery tooling.
  - *doctest*: Lightweight but weaker IDE integration.
  - *Bare CTest assert executables*: Rejected — poor failure reporting for 28 FRs' worth of
    boundary cases.

## R7. API documentation format

- **Decision**: Doxygen-format comments (`/** ... */` with `@brief`, `@param`, `@return`,
  `@throws`) on every exported entity. Comment prose follows ASD-STE100 and Zinsser rules:
  short sentences, active voice, one idea per sentence, imperative instructions. Doxygen
  comments never reference spec requirements (such as "FR-006"); implementation comments may
  include such references for traceability.
- **Rationale**: Plan instructions require Doxygen format and forbid spec references in API
  documentation, because consumers of the API do not have the spec; implementation comments
  are for maintainers, who do. The constitution (Principle V) dictates the writing style. No
  Doxygen build target is required in this phase — the format itself is the deliverable.
- **Alternatives considered**: Plain comments or Markdown docs — rejected; instructions
  mandate Doxygen format.

## R8. Representing storage modes with associated values

- **Decision**: One shared `Storage` value type (module `data.storage`) with a `Mode` enum
  (`FixedSize`, `FixedCapacity`, `InitialCapacity`, `VariableSize`) and a
  `std::optional<std::size_t>` value. Construction enforces: FixedSize/FixedCapacity/
  InitialCapacity require a value; VariableSize forbids one. String and List reuse it;
  Integer/Float bit widths use their own small enums (`B8/B16/B32/B64`, `B32/B64`) because
  their "no larger than" ordering rule differs from the exact-match rule for Storage.
- **Rationale**: String and List share identical storage semantics and the clarified
  exact-match comparison rule (same mode and same numeric value), so one type avoids duplicate
  logic. Integer/Float widths are a different concept with a different comparison direction,
  so merging them would blur the rules.
- **Alternatives considered**:
  - *Per-kind storage structs*: Duplicates identical validation and comparison code.
  - *`std::variant` of per-mode structs*: More ceremony than an enum + optional for four modes.

## R9. Placement of predefined (prebuilt) type constants

- **Decision**: Export each predefined/prebuilt `Type` constant from the concrete type module
  it belongs to: Integer constants (unspecified, signed/unsigned 8/16/32/64-bit) in
  `data.integer_type`; Float constants in `data.float_type`; String constants in
  `data.string_type`; the unspecified List and Sequence constants in `data.list_type` and
  `data.sequence_type`; the Numeric, Collection, and Sequenceable category constants in their
  category modules. Each constant is an accessor function returning
  `std::shared_ptr<const Type>`. No separate supported-types aggregation module exists.
- **Rationale**: Plan instructions require placing predefined type constants in their
  respective concrete type modules and returning predefined types as shared pointers of type
  objects. Co-location keeps each kind's factory, rules, and predefined forms in one module
  (Principle V) and lets consumers import only the kinds they use. Constants are exposed as
  accessor functions returning `std::shared_ptr<const Type>` backed by function-local static
  instances: initialization is deterministic and thread-safe, every caller shares one
  instance, and the result plugs directly into element-type parameters.
- **Alternatives considered**:
  - *Single aggregation module for all supported types*: Rejected — contradicts the plan
    instructions and couples every consumer to every kind.
  - *Exported global `Type` objects or `const Type&` accessors*: Rejected — dynamic
    initialization order across module units is unspecified, `Type` is non-copyable, and the
    plan instructions require shared-pointer returns.

## R10. Type-level computation and lazy description caching

- **Decision**: Compute and store each concrete type's `TypeLevel` during construction.
  Compute a data type's or data type category's description on its first request and cache it
  for later requests. Use `std::once_flag` and `std::call_once` for the per-instance
  description cache so simultaneous first requests initialize it safely and only once. The
  cache helper is shared library-internal code (see R11).
- **Rationale**: Type levels depend only on immutable construction properties, so computing
  them once avoids repeated classification. Many data types and categories may never need a
  description; lazy initialization avoids formatting and allocating one until requested,
  while caching avoids repeating that work afterward. `std::call_once` provides the required
  one-time, thread-safe initialization using the standard library.
- **Alternatives considered**:
  - *Recompute the level or description on every request*: Rejected — performs work that
    cannot change for immutable objects.
  - *Eagerly build every description in the constructor*: Rejected — incurs formatting and
    allocation costs for types whose descriptions are never requested.
  - *Unsynchronized mutable optional cache*: Rejected — concurrent first requests could race.

## R11. Module organization: implementation units and internal partitions

- **Decision**: Split each class module into up to three kinds of units:
  - a module interface unit (`.cppm`) that exports the class and its factory and predefined
    accessors with declarations and trivial inline definitions only;
  - module implementation units (`.cpp`, `module data.x;`) that hold all non-trivial
    method/function definitions;
  - internal partitions (`.cppm`, `module data.x:detail;`) for definitions a module's own
    units share without exporting them.

  Definitions used by multiple modules that are not part of the public interface — the
  one-time description cache, mandated diagnostic text and throw helpers, and description
  rendering — live in `.cppm` partition files of the dedicated library-internal `data.detail`
  module. C++ permits a partition to be imported only by units of its own module, so
  cross-module internals need a module of their own; `data.detail` is imported only by
  library code, is excluded from the documented public API, and consumers never import it.
  CMake lists all `.cppm` files (interfaces and partitions) in the `CXX_MODULES` file set and
  implementation units as ordinary sources; its dependency scanner orders compilation, and
  MSVC compiles partitions and implementation units with the proper flags automatically.
- **Rationale**: Plan instructions require implementation units for non-trivial definitions
  and internal partitions for shared non-public definitions. Keeping interfaces thin
  stabilizes importers against implementation edits and reduces rebuild cascades. A single
  detail module gives shared internals one home while keeping them out of the contract.
- **Alternatives considered**:
  - *One big `data` module with all classes as partitions*: Would let internals be true
    internal partitions, but contradicts the one-class-one-module instruction and makes every
    change rebuild the whole module.
  - *Header files for shared internals*: Rejected — plan instructions prefer modules over
    headers.
  - *Duplicating helpers per module*: Rejected — duplicate logic violates Principle V.

## R12. Naming and terminology

- **Decision**: The function that returns a `TypeId`'s stable name is `type_id_name`
  (module `data.type_id`), and comments call its result the "type ID name". `Type` provides
  no `short_name` (or other name) method; consumers obtain the name with
  `type_id_name(type->id())`. Project documents and comments refer to the initial types as
  "supported types". Spec FR-003's "short names" are exactly the type ID names.
- **Rationale**: Plan instructions mandate `type_id_name` over `short_name`, forbid a name
  method on `Type` because the type ID already provides the name, and require the
  "supported types" term. One name source avoids drift between duplicate accessors.
- **Alternatives considered**: A `short_name` free function and a convenience `Type` name
  method — rejected by explicit instruction; the convenience duplicate adds API surface
  without new information.
