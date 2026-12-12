# Research: Phase 4 Primitive Value Accessors

**Branch**: `005-primitive-accessors` | **Date**: 2026-12-10 | **Spec**: [spec.md](./spec.md)

No `NEEDS CLARIFICATION` markers remain. The decisions below apply the Phase 4
requirements to the existing C++23 module project.

## D1. One common accessor state owner

- **Decision**: Make `Accessor` an abstract polymorphic base that owns the irreversible
  read-only flag. It exposes `data_type()`, `set_read_only()`, and `is_read_only()`, and
  supplies a protected `ensure_mutable()` operation to concrete accessors.
- **Rationale**: The common requirement applies to current and future accessor kinds.
  One state representation and one diagnostic path prevent concrete updates from
  diverging.
- **Alternatives considered**: Duplicate a flag in each concrete accessor (creates
  inconsistent future behavior); enforce read-only only in embedded/adaptor storage
  (would omit assignment and future update operations).

## D2. Mutually exclusive tagged storage

- **Decision**: Each concrete accessor stores a `std::variant` whose alternatives are
  its 64-bit value and a `std::unique_ptr` to the matching adaptor. The variant always
  holds exactly one active alternative.
- **Rationale**: `std::variant` enforces the mutually exclusive state and gives safe
  destruction without hand-written union lifetime management. Direct construction is
  allocation-free; provider-backed construction has exclusive ownership.
- **Alternatives considered**: A raw union plus tag (adds manual destructor, move,
  and active-state error risk); parallel value and pointer fields (permits invalid
  dual state and obscures the invariant).

## D3. Validation failures and provider failures

- **Decision**: Report accessor construction, read-only, and range failures by throwing
  `std::invalid_argument` with the exact specified message. Do not catch, translate,
  retry, or suppress provider `set` or `get` exceptions.
- **Rationale**: Existing type-definition validation uses `std::invalid_argument`.
  The feature explicitly requires provider failures to reach callers unchanged.
- **Alternatives considered**: A custom result type (introduces a public error protocol
  absent elsewhere); status codes with out parameters (does not preserve provider
  exception identity).

## D4. Validation order and null inputs

- **Decision**: Validate provider constructors in this order: associated type is
  non-null and Access level, integer signedness is correct, then the adaptor is
  non-null. Treat a null type handle as the stated type-level failure. For updates,
  check read-only state first, then value range, then provider delegation.
- **Rationale**: This matches requirement ordering, avoids dereferencing invalid
  handles, and guarantees that read-only or out-of-range operations never call a
  provider.
- **Alternatives considered**: Validate adaptor presence first (changes the
  diagnostic for multiply-invalid input); allow a provider call to fail on invalid
  value (violates the pre-delegation requirement).

## D5. Copy, move, and assignment semantics

- **Decision**: Copy construction reads the source once, initializes embedded storage,
  and invokes the base constructor as mutable. Move construction reads nothing:
  embedded values are copied into the destination, and provider pointers are moved.
  Move construction copies the source read-only flag. Copy assignment calls the
  destination's normal `set` path with the source value, retaining destination type
  and storage mode. Move assignment is deleted.
- **Rationale**: This directly preserves the different snapshot and ownership
  requirements while reusing the same update checks and range validation.
- **Alternatives considered**: Copy provider ownership through a shared adaptor
  (violates exclusive ownership and detached snapshot behavior); overwrite destination
  type/mode during assignment (violates destination retention); default move assignment
  (creates provider state and type behavior not requested).

## D6. Numeric limit calculation

- **Decision**: Derive signed limits from the stored `IntegerStorage`: -128/127,
  -32768/32767, -2147483648/2147483647, or the `std::int64_t` range. Unsigned limits
  are 0 through 255, 65535, 4294967295, or the `std::uint64_t` range. Float bounds are
  the finite `float` or `double` maxima; reject non-finite input independently of the
  numeric inequality checks.
- **Rationale**: The associated immutable type is the authority for representability.
  Explicit finite limits cover every required edge, including NaN, which cannot be
  rejected reliably by ordinary ordering.
- **Alternatives considered**: Cast and round-trip test (can permit some unexpected
  conversions and hides the exact range rule); always use 64-bit limits (ignores the
  type's narrower storage).

## D7. Comparison contract

- **Decision**: Implement equality and the C++ three-way comparison operator for
  `Int`, `UInt`, and `Float`. Let relational operators be synthesized for the same
  concrete kind. `Int` and `UInt` return strong ordering; `Float` returns partial
  ordering.
- **Rationale**: One implementation supplies all six required comparisons. The
  comparison semantics match the underlying 64-bit values and C++ floating behavior.
  No cross-signed comparison is introduced.
- **Alternatives considered**: Six hand-written operators in every class (duplicates
  comparisons); compare adaptor objects or addresses (violates represented-value
  semantics).

## D8. Module and file organization

- **Decision**: Give the base, each concrete accessor, and each adaptor its own named
  module, with non-trivial method definitions in `.cpp` module implementation units.
  Group concrete primitive accessors under `src/accessors/primitive_types/` and place
  adaptor interfaces in the parallel `src/adaptors/primitive_types/` folder.
  Keep public interfaces in `.cppm`; retain global-module-fragment standard-library
  includes; do not introduce `import std`. Keep validation local until a helper is
  demonstrably shared; place any later shared private declaration in an internal
  partition rather than export it. Use concepts for genuine generic constraints and
  avoid adding templates solely to introduce a concept.
- **Rationale**: This follows the existing repository and the Phase 4 C++ constraints.
  Small interfaces remain separable, implementation code stays outside interface
  modules, concrete fixed-width APIs do not gain unnecessary templates, and the
  directory structure distinguishes consumer access from provider implementation
  contracts.
- **Alternatives considered**: Put all classes in one module interface (violates the
  class-per-module preference); use header templates for shared storage (violates the
  module preference and adds avoidable abstraction).

## D9. Test coverage

- **Decision**: Extend the existing GoogleTest target with one suite per concrete value
  kind plus common contract and refined identifier tests. Mock adaptors count calls,
  record type pointers and values, and can throw configured failures.
- **Rationale**: The main risks are exact diagnostics, boundary rejection, active
  storage dispatch, ownership transfer, and unchanged provider failure propagation.
  Existing tests already supply the regression suite for type behavior.
- **Alternatives considered**: A single broad accessor test file (reduces failure
  isolation); provider integration tests (out of scope because providers arrive in a
  later phase).
