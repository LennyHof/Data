# Research: Phase 3 Type System Refinements

**Branch**: `004-phase3-type-refinements` | **Date**: 2026-11-20 | **Spec**: [spec.md](./spec.md)

No `NEEDS CLARIFICATION` markers remain. The decisions below resolve how to apply the
specified hierarchy, shared-handle, and cache changes to the existing C++23 modules.

## D1. `Type` as the polymorphic ownership root

- **Decision**: Make `Type` the abstract root, derive `DataType` and
  `DataTypeCategory` directly from it, and derive `PrimitiveType` and `CompositeType`
  from `DataType`. Concrete classes remain final. `Type` stores common identity, level,
  accessor identifier, comparability, and the sole description cache.
- **Rationale**: This gives a true is-a relation and removes wrapper-owned `variant`,
  duplicate fields, and duplicate caches. It also makes implicit handle conversion to
  the common abstraction straightforward.
- **Alternatives considered**: Keep unique ownership behind a virtual proxy (fails the
  required is-a hierarchy); use public multiple inheritance to share behavior (adds
  ambiguous ownership and no benefit); mirror common fields in derived bases (retains
  the duplication this phase removes).

## D2. Common behavior with virtual description construction

- **Decision**: Keep `describe()` non-virtual on `Type`. It obtains its one cached text
  with a protected pure virtual `build_description()` call. Store the `DescriptionCache`
  only in `Type`. Keep virtual methods for compatibility dispatch under the same
  common root.
- **Rationale**: Description text and thread-safe build-once behavior remain unchanged
  while exactly one cache belongs to each complete type object. A non-virtual public
  method enforces the same caching path for every kind.
- **Alternatives considered**: One cache per concrete class (duplication and easy
  omission); eager description construction (changes constructor cost and possible
  failure timing); an external cache keyed by type address (weakens ownership and
  lifetime guarantees).

## D3. Shared `as<T>()` handles and intermediate targets

- **Decision**: Derive `Type` from `std::enable_shared_from_this<Type>`. A constrained
  `as<T>()` accepts descendants of `Type`, uses a checked `dynamic_cast` to verify
  membership, and returns `std::shared_ptr<const T>` made with the shared-pointer
  aliasing constructor. Concrete types identify requests with `kTypeId`; intermediate
  abstractions provide stable kind-name markers.
- **Rationale**: `dynamic_cast` covers concrete and intermediate levels without a
  growing switch, a TypeId for each abstraction, or unsafe casts. The aliasing owner
  keeps the complete object alive after every other handle is released.
- **Alternatives considered**: `static_cast` plus TypeId (cannot recognize primitive,
  composite, data-type, and category abstractions); clone the target on narrowing
  (changes identity); return `std::weak_ptr` (does not provide required lifetime);
  return a reference (does not satisfy independent ownership).

## D4. Factory and predefined return types

- **Decision**: Each factory returns `std::shared_ptr<const ConcreteType>` and uses
  `std::make_shared<const ConcreteType>`. Every predefined function returns the same
  concrete pointer type as its backing factory. Existing callers expecting
  `std::shared_ptr<const Type>` compile through the normal derived-to-base conversion.
- **Rationale**: This exposes kind-specific operations without conversion while
  preserving shared immutable ownership. It removes the old wrapper allocation and the
  need to allocate concrete content in a `unique_ptr`.
- **Alternatives considered**: Covariant function templates that still return a Type
  pointer (does not meet zero-conversion requirement); a wrapper with hidden accessors
  (duplicates the concrete API); by-value return (violates shared-handle behavior).

## D5. Accessor identifier representation

- **Decision**: Add public module `data.accessor_id` with enum class `AccessorId` and a
  display-name helper. `Type` stores `std::optional<AccessorId>`. Every concrete data
  type constructor computes and passes the optional value once; categories pass
  `std::nullopt`. The mapping is evaluated only after that type's level is known.
- **Rationale**: The optional precisely models absence at Compare level, and a
  constructor argument makes the immutable selection visible at the common root.
  Keeping it out of description text preserves all previous descriptions.
- **Alternatives considered**: Derive the identifier on every query (duplicates
  property switches and can diverge); encode it in TypeId (cannot distinguish String or
  Duration variants); add a virtual per-type query (stores no common state and permits
  inconsistent mutation).

## D6. Compatibility dispatch after the hierarchy reversal

- **Decision**: `Type::check_compatibility` delegates to a protected virtual
  provided-versus-required operation on the required `Type`. `DataType` and
  `DataTypeCategory` implement that operation and retain their existing concrete
  compatibility functions.
- **Rationale**: The public dispatch remains in the common abstraction. The required
  side still decides category versus data-type rules, and all existing diagnostics and
  nested positions remain unchanged.
- **Alternatives considered**: A TypeId switch in `Type` (duplicates concrete knowledge
  and requires Type to import every concrete module); move all checks to one global
  visitor (larger refactor with no required behavior change).

## D7. Validation coverage

- **Decision**: Extend the current GoogleTest target. Add compile-time assertions for
  factory and predefined concrete return types; runtime tests for all 16 concrete
  kinds, all 4 intermediate abstractions, mismatches, and handle lifetime; add the
  complete 15-member accessor mapping matrix and repeated/concurrent description tests.
  Retain all existing Phase 2 tests.
- **Rationale**: The risky changes are API type shapes, RTTI-based narrowing, ownership,
  and cache placement. Existing tests cover the preserved semantic behavior.
- **Alternatives considered**: Replace existing tests with broad integration tests
  (weakens precise regression diagnosis); rely only on compilation (cannot prove
  lifetime, mapping, or thread-safe caching behavior).

