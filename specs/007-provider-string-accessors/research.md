# Phase 0 Research: Provider String Accessors

## C++ and Build Surface

- **Decision**: Use C++23 named modules, CMake 3.28+ first-class module scanning,
  and Google Test through the existing CTest integration.
- **Rationale**: This is the current repository architecture and the Phase 6
  C++ planning input. It preserves IDE, build, and test workflow consistency.
- **Alternatives considered**: Header-based APIs were rejected because the
  feature requires continuing the module-first design. A separate provider
  library was rejected because it adds packaging complexity without a stated
  deployment boundary.

## Provider Factory Shape

- **Decision**: Export a `Provider` abstract class with separate pure virtual
  byte-string and UTF-8-string factory methods. Each method receives a shared
  exact `StringType` and returns a `std::unique_ptr` to the matching adaptor.
- **Rationale**: Separate strongly typed factories prevent encoding mismatches
  at the extension boundary, preserve exclusive ownership, and allow future
  adaptor kinds to be added without changing string accessor behavior.
- **Alternatives considered**: A type-erased factory would permit weaker
  compile-time guarantees and require more runtime dispatch. A provider object
  templated by adaptor kind would complicate externally implemented providers.

## Default Provider Identity and State

- **Decision**: `default_provider()` returns a reference to one predefined
  stateless provider. Factory methods create only per-call temporary adaptors.
- **Rationale**: A function-local static default provider has stable object
  identity, thread-safe initialization, no shared mutation, and no caller
  synchronization requirement.
- **Alternatives considered**: Per-call provider construction fails the
  required predefined identity. Shared mutable allocator state adds
  synchronization and unnecessary ownership coupling.

## Adaptor Data Lifetime

- **Decision**: `get` operations return `std::string_view` or
  `std::u8string_view` views whose validity is controlled by the adaptor
  contract. Default adaptor views remain valid until the next mutating
  operation or adaptor destruction.
- **Rationale**: Existing views provide zero-copy delegation. The lifetime rule
  documents the unavoidable relation between a returned view and adaptor
  storage without copying provider data.
- **Alternatives considered**: Returning owning strings would change the
  specified public contract, add copies, and obscure external-provider
  lifetime behavior.

## Storage Initialization and Validation

- **Decision**: Default byte adaptors resize for Fixed Size and reserve for
  Fixed or Initial Capacity. Default UTF-8 adaptors reserve for Fixed or
  Initial Capacity. Variable Size starts empty. `ByteString` enforces Fixed
  Size and Fixed Capacity maxima; `Utf8String` enforces Fixed Capacity.
  Initial Capacity and Variable Size remain growable.
- **Rationale**: Initialization follows the storage descriptor while semantic
  limits remain in the accessor. This rejects invalid updates before provider
  delegation and preserves reservation hints.
- **Alternatives considered**: Enforcing every bound inside adaptors would
  duplicate rules and allow custom providers to observe invalid requests.
  Treating Initial Capacity as a maximum violates the specification.

## Copy and Move Semantics

- **Decision**: Copy construction creates a fresh default-provider adaptor,
  reads the source once, and initializes the new snapshot. Copy assignment
  validates the destination first and delegates one `set`. Move construction
  transfers exact type and adaptor ownership and copies read-only state without
  reading storage. Move assignment remains deleted.
- **Rationale**: This matches existing concrete accessors and makes copies
  independent of external provider objects.
- **Alternatives considered**: Copying external adaptor objects is not
  generally possible. Copy-on-write would add hidden shared state and conflict
  with explicit destination-storage ownership.

## Module and Class Organization

- **Decision**: Give each provider, default provider, adaptor, default adaptor,
  and concrete accessor its own module. Keep interfaces in `.cppm` and
  non-trivial implementation in `.cpp`. Shared internal helpers, if needed,
  use an internal `.cppm` partition.
- **Rationale**: This satisfies the Phase 6 C++ organization requirements and
  follows the existing primitive accessor layout.
- **Alternatives considered**: Combining both string kinds into one module
  would reduce files but violate one-class-per-module guidance.

## Value Integration

- **Decision**: Extend `supported_value_accessor` and each `Value` dispatch
  branch to include both string kinds. Add exact `std::string_view` and
  `std::u8string_view` mapping branches in `data_type_for`.
- **Rationale**: It reuses the established `AccessorId` dispatch and keeps
  diagnostics and ownership rules consistent with numeric values.
- **Alternatives considered**: A string-specific wrapper inside `Value` would
  duplicate accessor behavior and bypass the common value contract.

## Validation Strategy

- **Decision**: Add focused Google Test suites for contracts, default storage,
  accessors, type mapping, and `Value`; then run the existing full CTest suite.
- **Rationale**: Focused tests verify call counts, exact types, diagnostics,
  bytes, boundary conditions, and ownership. The full suite protects preserved
  numeric and type-system behavior.
- **Alternatives considered**: Testing only through `Value` would leave public
  provider and custom-adaptor contracts under-covered.
