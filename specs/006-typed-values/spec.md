# Feature Specification: Typed Values

**Feature Branch**: `006-typed-values`

**Created**: 2026-12-18

**Status**: Draft

**Input**: User description: "Use the existing implementation and additional requirements listed in Phase5Specify.md to generate the specification."

## Overview

Phase 5 adds a general `Value` object to the Data library. A value represents one initialized instance of an access-level data type and exposes the concrete accessor needed to read, update, or compare that instance.

Consumers can create a value from a supported C++ numeric value, from an access-level data type, or by transferring ownership of an existing concrete accessor. Values preserve the associated data type and select the correct concrete accessor from that type's accessor identifier.

This phase also extends the signed integer, unsigned integer, and floating-point accessors so each can create a zero-initialized value from an access-level data type. The existing accessor validation, storage, provider, read-only, comparison, and ownership behavior remains unchanged.

Support is intentionally limited to the `Int`, `UInt`, and `Float` accessor kinds already provided by the library. Other value kinds and C++ type mappings remain out of scope until their concrete accessors exist.

## Clarifications

### Session 2026-12-18

- Q: How should rejected `Value` operations report failures to callers? → A: Throw `std::invalid_argument` for `Value` validation and mismatch failures, while provider/accessor failures propagate unchanged.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Create a typed value from a C++ value (Priority: P1)

A library consumer initializes a `Value` directly from a supported signed integer, unsigned integer, or floating-point C++ value without manually choosing an accessor or data type.

**Why this priority**: Direct construction is the shortest path for ordinary consumers and makes the new value abstraction useful without additional setup.

**Independent Test**: Construct a value from every supported C++ numeric type, inspect its data type and concrete accessor, and verify that the stored value is unchanged.

**Acceptance Scenarios**:

1. **Given** a supported signed 8-, 16-, 32-, or 64-bit C++ integer, **When** a consumer constructs a `Value`, **Then** the value exposes the matching predefined signed integer data type, uses the `Int` accessor, and contains the supplied value.
2. **Given** a supported unsigned 8-, 16-, 32-, or 64-bit C++ integer, **When** a consumer constructs a `Value`, **Then** the value exposes the matching predefined unsigned integer data type, uses the `UInt` accessor, and contains the supplied value.
3. **Given** a supported 32- or 64-bit C++ floating-point value, **When** a consumer constructs a `Value`, **Then** the value exposes the matching predefined float data type, uses the `Float` accessor, and contains the supplied value.
4. **Given** a direct value for a narrow numeric type, **When** the caller reads through its concrete accessor, **Then** the value is constrained by the exact mapped storage width rather than a wider default type.
5. **Given** a C++ numeric value outside a mapped accessor's representable range, **When** construction is attempted, **Then** construction is rejected without producing a partially initialized `Value`.

---

### User Story 2 - Create an initialized value from a data type (Priority: P1)

A library consumer initializes a value when the data type is known but no initial C++ value is available. The selected numeric accessor starts with zero while retaining the supplied access-level data type.

**Why this priority**: Type-directed zero initialization is necessary for fields and records created before application-specific values are assigned.

**Independent Test**: Create values from each supported access-level integer and float type and confirm their concrete accessor, type identity, and zero initial value. Attempt creation from compare-level types and confirm rejection.

**Acceptance Scenarios**:

1. **Given** an access-level signed integer type, **When** a consumer constructs a `Value` from that type, **Then** the value contains an `Int` accessor whose associated type is the supplied type and whose initial value is zero.
2. **Given** an access-level unsigned integer type, **When** a consumer constructs a `Value` from that type, **Then** the value contains a `UInt` accessor whose associated type is the supplied type and whose initial value is zero.
3. **Given** an access-level float type, **When** a consumer constructs a `Value` from that type, **Then** the value contains a `Float` accessor whose associated type is the supplied type and whose initial value is zero.
4. **Given** an integer or float type that is below Access level, **When** a concrete accessor or `Value` is constructed from that type, **Then** construction is rejected before an uninitialized value can be observed.
5. **Given** an access-level data type whose accessor identifier is not supported in this phase, **When** construction of a `Value` is attempted, **Then** construction reports that the accessor kind is unsupported and no `Value` is created.

---

### User Story 3 - Transfer a concrete accessor into a value (Priority: P2)

A library consumer with an already initialized supported accessor transfers ownership of it into a `Value` without copying its state or losing its read-only behavior.

**Why this priority**: Ownership transfer lets consumers reuse existing accessor construction paths, including provider-backed accessors, under the uniform `Value` contract.

**Independent Test**: Move embedded and provider-backed `Int`, `UInt`, and `Float` objects into values, verify that each is usable through `Value`, and verify that existing state and read-only behavior are preserved.

**Acceptance Scenarios**:

1. **Given** an initialized supported accessor, **When** it is moved into a `Value`, **Then** the `Value` owns that exact accessor state and reports the accessor's data type.
2. **Given** a provider-backed supported accessor, **When** it is moved into a `Value`, **Then** ownership of the provider-backed state transfers and remains valid through the value.
3. **Given** a read-only supported accessor, **When** it is moved into a `Value`, **Then** the value's concrete accessor remains read-only.
4. **Given** a moved-from accessor, **When** a consumer attempts to use the old object, **Then** the caller has no supported expectation of value access; the valid owner is the new `Value`.

---

### User Story 4 - Copy, move, and assign values safely (Priority: P1)

A library consumer duplicates or transfers a `Value` without changing its represented accessor kind and without creating an invalid empty wrapper through assignment.

**Why this priority**: Predictable copy and move behavior is required for values to participate in ordinary library workflows while preserving their core invariant.

**Independent Test**: Copy and move values of all three supported kinds, assign between equal and unlike accessor kinds, and verify values, data types, diagnostics, and source or destination state.

**Acceptance Scenarios**:

1. **Given** a `Value` containing a supported concrete accessor, **When** the value is copy-constructed, **Then** the copy independently contains the same concrete accessor kind, current value, and associated data type.
2. **Given** a read-only `Value`, **When** it is copy-constructed, **Then** its concrete accessor follows the existing concrete-accessor copy rule: the copy is an independent, mutable snapshot.
3. **Given** a `Value` containing embedded or provider-backed storage, **When** the value is move-constructed, **Then** ownership and read-only state transfer to the destination.
4. **Given** two values with the same accessor identifier, **When** copy assignment is performed, **Then** the source's current value is assigned through the destination concrete accessor and the destination retains its existing data type and storage mode.
5. **Given** a source `Value` and destination `Value` with unlike accessor identifiers, **When** copy assignment is attempted, **Then** the operation reports `Value of data type {} cannot be assigned to a value of data type {}.`, substituting the source type name and destination type name.
6. **Given** a same-kind assignment that cannot fit the destination's storage width, **When** assignment is attempted, **Then** the existing concrete accessor range error is reported and the destination value remains unchanged.
7. **Given** a `Value`, **When** a consumer considers move assignment, **Then** that operation is not part of the supported contract because it could leave the destination without an accessor.
8. **Given** a read-only destination value, **When** copy assignment is attempted, **Then** the existing read-only update rejection occurs before the source provider is read.

---

### User Story 5 - Inspect and use a value's concrete accessor (Priority: P2)

A library consumer discovers a `Value`'s data type and safely requests the concrete accessor when type-specific operations are needed.

**Why this priority**: A uniform wrapper is useful only if consumers can retain type safety while narrowing to the concrete behavior they need.

**Independent Test**: Ask values of every supported kind for their data type and matching concrete accessor, then request each unlike accessor and verify the exact mismatch diagnostic.

**Acceptance Scenarios**:

1. **Given** any initialized `Value`, **When** its data type is requested, **Then** the value returns the same data type exposed by its contained accessor.
2. **Given** a `Value` and a matching concrete accessor request, **When** `as` is called, **Then** it exposes that contained accessor for type-specific read or update operations.
3. **Given** a `Value` and an unlike concrete accessor request, **When** `as` is called, **Then** the operation reports `Value is a {}, not a {}.`, naming the contained accessor identifier and requested accessor identifier.
4. **Given** a matching accessor request on an immutable `Value`, **When** `as` is called, **Then** consumers can inspect the accessor without gaining a way to mutate through the immutable view.

### Edge Cases

- A data-type-only constructor receives a null data type, a compare-level type, or a type with no accessor identifier; construction must fail rather than create an invalid value.
- A direct C++ numeric value may be at the minimum or maximum of its mapped type; exact boundary values are accepted and values outside the mapped range are rejected.
- A same-kind copy assignment may target a narrower storage width; the destination accessor's existing range validation controls acceptance and preserves the prior value on rejection.
- A value's contained accessor may use embedded or provider-backed storage; copy, move, assignment, and inspection must preserve each path's established behavior.
- A provider read or update can fail; the concrete accessor propagates that failure unchanged and existing rollback behavior is not strengthened by the `Value` wrapper.
- An unsupported accessor identifier must never be silently interpreted as one of the three supported numeric accessors.
- A copied provider-backed value remains an independent snapshot according to the existing concrete accessor copy behavior; it does not share provider ownership.
- A moved-from value must not be reused through its concrete-accessor operations.

## Requirements *(mandatory)*

### Functional Requirements

**C++ type mapping**

- **FR-001**: The library MUST provide a generic `data_type_for` facility that returns the predefined data type corresponding to a supported C++ numeric type.
- **FR-002**: `data_type_for<std::int8_t>()` MUST return the predefined `int8()` data type.
- **FR-003**: `data_type_for<std::int16_t>()` MUST return the predefined `int16()` data type.
- **FR-004**: `data_type_for<std::int32_t>()` MUST return the predefined `int32()` data type.
- **FR-005**: `data_type_for<std::int64_t>()` MUST return the predefined `int64()` data type.
- **FR-006**: `data_type_for<std::uint8_t>()` MUST return the predefined `uint8()` data type.
- **FR-007**: `data_type_for<std::uint16_t>()` MUST return the predefined `uint16()` data type.
- **FR-008**: `data_type_for<std::uint32_t>()` MUST return the predefined `uint32()` data type.
- **FR-009**: `data_type_for<std::uint64_t>()` MUST return the predefined `uint64()` data type.
- **FR-010**: `data_type_for<std::float32_t>()` MUST return the predefined `float32()` data type.
- **FR-011**: `data_type_for<std::float64_t>()` MUST return the predefined `float64()` data type.
- **FR-012**: Data-type mappings MUST be added only for C++ types whose corresponding concrete accessor exists and supports the construction paths required by `Value`; unrelated C++ types MUST not be assigned a mapping by this phase.

**Accessor type-directed construction**

- **FR-013**: `Int` MUST provide construction from an integer data type, retain that exact type, and initialize its embedded storage to zero.
- **FR-014**: `Int` type-directed construction MUST reject a null or non-Access integer type with `Integer type must be access level.`
- **FR-015**: `Int` type-directed construction MUST continue to reject unsigned integer types with the existing signedness diagnostic `Integer type must be signed.`
- **FR-016**: `UInt` MUST provide construction from an integer data type, retain that exact type, and initialize its embedded storage to zero.
- **FR-017**: `UInt` type-directed construction MUST reject a null or non-Access integer type with `Integer type must be access level.`
- **FR-018**: `UInt` type-directed construction MUST continue to reject signed integer types with the existing signedness diagnostic `Integer type must be unsigned.`
- **FR-019**: `Float` MUST provide construction from a float data type, retain that exact type, and initialize its embedded storage to zero.
- **FR-020**: `Float` type-directed construction MUST reject a null or non-Access float type with `Float type must be access level.`
- **FR-021**: Type-directed construction of a supported numeric accessor MUST use embedded storage and MUST remain compatible with the accessor's existing read, update, validation, read-only, copy, move, assignment, comparison, and provider-backed behavior.

**Value ownership and construction**

- **FR-022**: A `Value` MUST own exactly one initialized concrete accessor.
- **FR-023**: `Value` MUST have no supported no-argument construction because no concrete accessor can be inferred in that case.
- **FR-024**: Copy construction of a `Value` MUST inspect the source accessor identifier, select the corresponding concrete accessor, and copy that accessor.
- **FR-025**: In this phase, `Value` copy construction MUST support `Int`, `UInt`, and `Float` accessors and MUST reject any unsupported accessor identifier rather than selecting an incorrect accessor.
- **FR-026**: Move construction of a `Value` MUST transfer ownership of the source accessor without copying its provider-backed state.
- **FR-027**: A `Value` MUST provide construction by moving an already initialized supported concrete accessor into the value.
- **FR-028**: A `Value` MUST provide construction from a data type when the associated concrete accessor supports type-directed construction.
- **FR-029**: Construction from a data type MUST select the concrete accessor by the type's accessor identifier.
- **FR-030**: Construction from a null or compare-level data type MUST be rejected by throwing `std::invalid_argument` because such a type cannot identify a concrete accessor at Access level.
- **FR-031**: Construction from a supported access-level data type MUST preserve that exact type and create a zero-initialized embedded accessor.
- **FR-032**: Construction from an access-level data type with an unsupported accessor identifier MUST throw `std::invalid_argument` naming the unsupported kind and MUST not fall back to another accessor.
- **FR-033**: Construction from a supported C++ numeric value MUST first resolve `data_type_for` for the value's exact C++ type.
- **FR-034**: Construction from a supported C++ numeric value MUST select the concrete accessor from the mapped type's accessor identifier and MUST initialize that accessor with the supplied value.
- **FR-035**: The resulting `Value` MUST expose the exact predefined data type selected by the C++ mapping, including its signedness and storage width.
- **FR-036**: Direct construction from a supported C++ numeric value MUST preserve existing concrete-accessor range and finite-value validation behavior.

**Value assignment**

- **FR-037**: Copy assignment between two `Value` objects MUST compare their accessor identifiers before reading or updating either concrete accessor.
- **FR-038**: If the accessor identifiers differ, copy assignment MUST throw `std::invalid_argument` with `Value of data type {} cannot be assigned to a value of data type {}.`, substituting the source data type name and destination data type name.
- **FR-039**: If the accessor identifiers match, copy assignment MUST downcast both values to the corresponding concrete accessor and invoke the concrete accessor's copy assignment.
- **FR-040**: Matching-kind copy assignment MUST retain the destination's data type and storage mode.
- **FR-041**: Matching-kind copy assignment MUST preserve the concrete accessor's current read-only, provider, range, and failure behavior.
- **FR-042**: `Value` MUST not support move assignment.

**Value inspection**

- **FR-043**: `Value` MUST expose a `data_type` operation that returns the data type exposed by its contained accessor.
- **FR-044**: `Value` MUST expose a generic `as` operation that accepts a concrete accessor type.
- **FR-045**: A matching `as` request MUST return access to the contained concrete accessor without copying it.
- **FR-046**: A mutable `Value` MUST allow supported operations through a matching mutable concrete accessor; an immutable `Value` MUST expose only an immutable accessor view.
- **FR-047**: The `as` operation MUST compare the requested concrete accessor's identifier with the contained accessor's identifier before downcasting.
- **FR-048**: If those identifiers do not match, `as` MUST throw `std::invalid_argument` with `Value is a {}, not a {}.`, substituting the contained identifier name and requested identifier name.
- **FR-049**: A matching `as` request MUST expose the concrete accessor's existing behavior without changing its data type, value, storage mode, or ownership.

**Preserved behavior and scope**

- **FR-050**: Existing behavior for data types, type levels, accessor identifiers, concrete accessor validation, adaptors, comparisons, compatibility, descriptions, and predefined types MUST remain unchanged except for the required accessor construction additions.
- **FR-051**: This phase MUST support `Value` construction, copy, move, assignment, and accessor narrowing only for the `Int`, `UInt`, and `Float` accessor kinds.
- **FR-052**: Addition of concrete accessors for `Boolean`, strings, dates, times, durations, decimal, collections, sequences, maps, and sets MUST be deferred to later phases.
- **FR-053**: `Value` validation and mismatch failures MUST throw `std::invalid_argument`; failures originating from a contained or delegated concrete accessor, including provider failures, MUST propagate unchanged.

### Key Entities

- **Value**: An initialized wrapper that owns one concrete accessor and represents one instance of an access-level data type.
- **Concrete Accessor**: The type-specific interface that stores or delegates access to a value and is selected by an accessor identifier.
- **Supported Numeric Accessor**: An `Int`, `UInt`, or `Float` accessor supported by this phase's `Value` behavior.
- **Accessor Identifier**: The stable selector connecting an access-level data type to its concrete accessor kind.
- **Data Type**: The existing immutable definition that supplies a level, accessor identifier, constraints, and descriptive identity for a value.
- **C++ Type Mapping**: The association from a supported fixed-width C++ numeric type to its predefined access-level data type.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: 100% of the ten specified C++ numeric type mappings return the exact predefined data type named in the specification.
- **SC-002**: For 100% of tested supported C++ values, constructing a `Value` preserves the value, inferred data type, signedness, storage width, and concrete accessor kind.
- **SC-003**: For every supported access-level integer and float type, type-directed construction produces a zero-initialized concrete accessor and `Value` that retain the exact supplied type.
- **SC-004**: 100% of construction attempts using a null or compare-level type or an unsupported accessor identifier throw `std::invalid_argument` before a usable `Value` exists.
- **SC-005**: Copy construction preserves the concrete kind, associated type, and observable value for 100% of tested `Int`, `UInt`, and `Float` values.
- **SC-006**: Move construction transfers 100% of tested embedded values, provider ownership, and read-only state to the destination `Value`.
- **SC-007**: 100% of matching-kind copy assignments retain the destination data type and storage mode while assigning the source value through the destination accessor.
- **SC-008**: 100% of tested unlike-kind assignments throw `std::invalid_argument` with the exact required diagnostic and leave the destination unchanged.
- **SC-009**: 100% of tested requests for the matching concrete accessor return the contained object, while every unlike-kind request throws `std::invalid_argument` with the exact required diagnostic.
- **SC-010**: Every existing automated check for data types, compatibility, accessors, providers, range validation, comparisons, and read-only behavior continues to pass without semantic regressions.
- **SC-011**: Every invalid numeric assignment or construction is rejected by the existing concrete accessor validation before provider update delegation occurs, and the previous destination value remains unchanged.
- **SC-012**: Library consumers can create, inspect, copy, move, and assign all three supported `Value` kinds without using provider-specific or storage-specific setup.

## Assumptions

- The `std::uint65_t` entry in the Phase 5 input is a typographical error for the C++ fixed-width type `std::uint64_t`.
- `std::float32_t` and `std::float64_t` are available on the library's target platform and represent 32-bit and 64-bit floating-point values.
- An access-level `IntegerType` with signed encoding selects `Int`; an access-level `IntegerType` with unsigned encoding selects `UInt`.
- A `Value` type can preserve the exact mapped data type while initializing a concrete accessor through a combination of the new type-directed constructor and the existing concrete update behavior.
- Concrete accessors retain responsibility for range validation, finite floating-point validation, provider delegation, read-only updates, and concrete comparison behavior.
- A copied provider-backed accessor is an independent embedded snapshot, consistent with the existing accessor copy contract.
- A moved-from accessor or `Value` is not required to support further value access.
- The exact names produced by accessor-identifier diagnostics are the established identifier names; the examples in this specification preserve the required sentence shape.
- Composite and non-numeric primitive values remain excluded until concrete accessors are introduced in later phases.
