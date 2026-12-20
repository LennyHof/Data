# Research: Phase 5 Typed Values

**Branch**: `006-typed-values` | **Date**: 2026-12-18 | **Spec**: [spec.md](./spec.md)

No `NEEDS CLARIFICATION` markers remain. The decisions apply the specification,
the project constitution, and `Phase5PlanCpp.md` to the existing C++23 module
library.

## D1. Exact compile-time C++ mappings

- **Decision**: Expose a constrained `data_type_for<T>()` function template in
  its own `data.data_type_for` module. The constraint accepts only
  `std::int8_t`, `std::int16_t`, `std::int32_t`, `std::int64_t`,
  `std::uint8_t`, `std::uint16_t`, `std::uint32_t`, `std::uint64_t`,
  `std::float32_t`, and `std::float64_t`. Each accepted type returns the exact
  corresponding predefined shared type.
- **Rationale**: Exact constraints prevent implicit or wider fallback mappings,
  preserve signedness and width, and reject future unsupported mappings at
  compile time.
- **Alternatives considered**: A runtime type switch (requires type erasure and
  moves a compile-time error to runtime); partial traits with a generic fallback
  (could silently broaden the contract); map native `char`, `short`, `int`, and
  `long` names (width and aliasing are not portable).

## D2. Type-directed accessor construction

- **Decision**: Add one constructor from the exact data-type handle to `Int`,
  `UInt`, and `Float`. Construct with embedded storage value zero. Validate
  nullness, Access level, and integer signedness before a concrete object is
  returned.
- **Rationale**: This construction path supplies the default state required by
  `Value` while retaining the exact immutable type. It does not introduce a
  provider or duplicate the concrete numeric validation logic.
- **Alternatives considered**: Build a 64-bit accessor then replace its type
  (would weaken type immutability and may leave intermediate state); use a
  synthetic adaptor for zero (adds an unnecessary provider object).

## D3. Single-owner `Value` representation

- **Decision**: `Value` owns one `std::unique_ptr<Accessor>`. A valid `Value`
  always publishes a non-null pointer created from one of the three supported
  accessors. Moved-from values are not required to support further accessor
  operations.
- **Rationale**: The existing polymorphic base provides common type and
  read-only access. Exclusive ownership matches provider ownership and the
  invariant that the wrapper has exactly one concrete accessor.
- **Alternatives considered**: `std::variant<Int, UInt, Float>` (duplicates the
  variant of accessor implementations and complicates future kinds);
  `std::shared_ptr<Accessor>` (allows incidental multiple ownership and violates
  the single-owner transfer contract).

## D4. Concrete dispatch and stable identifiers

- **Decision**: Add `static constexpr AccessorId kAccessorId` to `Int`, `UInt`,
  and `Float`. Runtime factories inspect the data type's optional identifier,
  while constrained generic `as<T>()` uses `T::kAccessorId`. Compare the
  identifiers before a `static_cast`.
- **Rationale**: Identifier-first dispatch satisfies the required safe narrowing
  and avoids relying on RTTI failures for public mismatch diagnostics. Stable
  constants let concepts constrain generic operations to supported accessors.
- **Alternatives considered**: `dynamic_cast` followed by translation of a null
  result (does not explicitly compare the requested and contained identifiers);
  an additional virtual identifier on every current and future accessor
  (duplicates data already exposed by the associated data type).

## D5. Direct C++ construction and validation

- **Decision**: A constrained direct-value constructor first obtains
  `data_type_for<T>()`, creates a zero-initialized accessor with that exact type,
  then calls its normal `set` operation with the supplied value. The C++ input
  is converted only to the corresponding concrete accessor's established
  64-bit API after the exact mapping has fixed the destination width.
- **Rationale**: The concrete accessor remains the single authority for narrow
  storage range and finite floating-point validation. Failed initialization
  occurs before the `Value` owns or exposes an accessor.
- **Alternatives considered**: Construct with the existing 64-bit direct
  accessor constructors (would select `int64()`, `uint64()`, or `float64()`
  instead of the exact mapped width); duplicate validation in `Value` (creates
  divergent failure behavior).

## D6. Copy, move, and assignment semantics

- **Decision**: Copy construction dispatches by identifier and invokes the
  selected concrete copy constructor. Move construction transfers the unique
  pointer without reading it. Copy assignment dispatches only after comparing
  identifiers, then delegates to the concrete copy assignment. Move assignment
  and default construction are deleted.
- **Rationale**: This exactly preserves the existing detached-copy,
  provider-move, destination-retention, and read-only contracts while keeping
  the polymorphic owner valid. Identifier comparison before concrete access
  prevents a provider read during unlike-kind assignment.
- **Alternatives considered**: Add a virtual clone operation to `Accessor`
  (changes the common API despite only three required kinds); assign by
  replacing the destination accessor (violates destination type and storage
  retention); defaulted move assignment (can leave the destination empty).

## D7. `as<T>()` result form

- **Decision**: `as<T>()` returns `T&` for a mutable `Value` and `const T&` for a
  `const Value`. It is constrained to `Int`, `UInt`, and `Float`, compares
  identifiers first, and returns no copy or shared handle.
- **Rationale**: References preserve the contained object's state, mutation
  rules, and ownership. The const overload prevents mutation through an
  immutable wrapper, while a shared handle would create a second owner and a
  value copy would hide updates.
- **Alternatives considered**: Pointer results (allow an additional null state);
  copied accessor results (break ownership and update semantics); unrestricted
  `Accessor`-derived types (would expose unsupported phases before their
  accessors exist).

## D8. Failure contract

- **Decision**: `Value`-originated validation and mismatch errors throw
  `std::invalid_argument`. Existing accessor validation and adaptor exceptions
  propagate unchanged. Local construction failures never publish an owned
  accessor, and unlike-kind or locally invalid assignment leaves the destination
  unchanged.
- **Rationale**: This matches the clarified public behavior and the established
  accessor contract. It preserves provider exception identity and exact
  diagnostics.
- **Alternatives considered**: A custom result type (introduces a second public
  error protocol); wrapping exceptions (loses the provider exception type).

## D9. Module and test organization

- **Decision**: Put `data_type_for` under `src/types/`, `Value` under
  `src/values/`, and place non-trivial implementation in `.cpp` units. Keep
  public templates and concepts in `.cppm` interfaces. Extend the existing
  static library and GoogleTest target rather than adding another library.
- **Rationale**: The arrangement follows the module-per-class convention and
  separates type mapping from value ownership without multiplying public
  aggregates.
- **Alternatives considered**: Put `Value` in the accessors folder (blurs the
  owner/wrapped-accessor distinction); a header implementation (contradicts the
  module preference); a separate library (adds build complexity without a
  deployment boundary).

## D10. Unsupported-kind diagnostic

- **Decision**: For construction from a data type whose identifier is not
  supported, throw `std::invalid_argument` with
  `Value does not support the {name} accessor.` where `{name}` comes from
  `accessor_id_name`.
- **Rationale**: The specification requires the unsupported kind to be reported,
  but does not prescribe wording. A stable complete sentence gives tests a
  deterministic contract and avoids silently falling back to a numeric kind.
- **Alternatives considered**: Reuse `"Unknown accessor identifier"` (does not
  distinguish a valid but unsupported future kind); a null return (could create
  an invalid or silently absent value).
