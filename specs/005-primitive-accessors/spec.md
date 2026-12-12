# Feature Specification: Phase 4 Primitive Value Accessors

**Feature Branch**: `005-primitive-accessors`

**Created**: 2026-12-10

**Status**: Draft

**Input**: User description: "Use the existing implementation and additional requirements listed in Phase4Specify.md to generate the specification." (Phase 4: accessor identifiers, read-only accessor behavior, and signed integer, unsigned integer, and float accessors and adaptors.)

## Overview

Phase 4 adds the first value-access layer to the Data library. Library consumers can create signed integer, unsigned integer, and floating-point values that are described by the existing access-level type system, read and update those values through a consistent public contract, and connect them to data provided by another component through type-specific adaptors.

Small values can use storage inside their accessor, while provider-backed values can delegate access to an adaptor. Every accessor retains the existing data type that governs validation. Every accessor also supports a permanent read-only mode, so consumers can safely expose values without permitting later updates.

This phase also refines the existing accessor identifiers so integer signedness and time-zone mode select distinct identifiers. Other existing type behavior remains unchanged.

## Clarifications

### Session 2026-12-10

- Q: When an accessor is copied or moved while read-only, should the destination also be read-only? → A: Copy creates a mutable snapshot; move preserves the source state.
- Q: What should happen when a provider-backed accessor is constructed with a null adaptor? → A: Reject construction with the diagnostic `Adaptor must not be null.`
- Q: Should floating-point accessors reject NaN and positive or negative infinity? → A: Reject NaN and both infinities.
- Q: Should `Int` reject unsigned integer types and `UInt` reject signed integer types during construction? → A: Reject constructor type mismatches; no cross-signed `set` overloads.
- Q: When an adaptor read or update reports a failure, what should the accessor do? → A: Propagate the provider failure unchanged; provider update state is unspecified on failure.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Work with numeric values through a consistent interface (Priority: P1)

A library consumer creates a signed integer, unsigned integer, or floating-point accessor and reads, updates, and compares its value without knowing how the value is stored.

**Why this priority**: This is the primary user value of the phase and establishes the common accessor behavior required by all later value kinds.

**Independent Test**: Create each numeric accessor with embedded storage, perform reads and valid updates, compare its value with others, make it read-only, and confirm every attempted update then fails with the required diagnostic.

**Acceptance Scenarios**:

1. **Given** an embedded signed 64-bit integer accessor, **When** a consumer sets and reads valid signed values, **Then** the latest accepted value is returned.
2. **Given** an embedded unsigned 64-bit integer accessor, **When** a consumer sets and reads valid unsigned values, **Then** the latest accepted value is returned.
3. **Given** an embedded 64-bit floating-point accessor, **When** a consumer sets and reads valid floating-point values, **Then** the latest accepted value is returned.
4. **Given** any two accessors of the same numeric kind, **When** their values are compared, **Then** equality, inequality, and all four ordering comparisons agree with their current values.
5. **Given** an accessor in read-only mode, **When** a consumer attempts any supported update, **Then** the update is rejected and the error is "Unable to update a read-only value."
6. **Given** an accessor that is not read-only, **When** a consumer changes it to read-only and later attempts to change that state again, **Then** it remains read-only for its lifetime.

---

### User Story 2 - Preserve provider-backed values behind adaptors (Priority: P1)

A data-provider consumer supplies an adaptor for a signed integer, unsigned integer, or floating-point value. A library consumer accesses that value through the corresponding concrete accessor while the accessor delegates reads and updates to the provider.

**Why this priority**: Adaptors let the value interface work with provider-owned storage and data sources without exposing provider-specific behavior.

**Independent Test**: Pair each concrete accessor with a mock adaptor, verify the correct type and value are passed for every read and update, and verify the resulting value is visible to the caller.

**Acceptance Scenarios**:

1. **Given** a signed integer adaptor and an access-level signed integer type, **When** a consumer reads or updates the accessor, **Then** the accessor delegates to the adaptor with that type and the requested value.
2. **Given** an unsigned integer adaptor and an access-level unsigned integer type, **When** a consumer reads or updates the accessor, **Then** the accessor delegates to the adaptor with that type and the requested value.
3. **Given** a floating-point adaptor and an access-level float type, **When** a consumer reads or updates the accessor, **Then** the accessor delegates to the adaptor with that type and the requested value.
4. **Given** an accessor constructed with an adaptor and an integer or float type that is not access-level, **When** construction is attempted, **Then** the documented type-level diagnostic is reported.
5. **Given** a numeric accessor constructed with a null adaptor, **When** construction is attempted, **Then** it is rejected with the diagnostic "Adaptor must not be null."
6. **Given** an `Int` adaptor with an unsigned integer type or a `UInt` adaptor with a signed integer type, **When** construction is attempted, **Then** the matching signedness diagnostic is reported.

---

### User Story 3 - Safely copy, move, and assign numeric accessors (Priority: P2)

A library consumer transfers numeric accessors while retaining predictable ownership and value behavior. Copying produces an independent value snapshot; moving transfers provider ownership when an adaptor is present.

**Why this priority**: Numeric values must remain usable in ordinary library workflows without accidental aliasing or use of an exhausted provider handle.

**Independent Test**: Exercise copy construction, move construction, and assignment for embedded and adaptor-backed values, then confirm the specified source and destination behavior.

**Acceptance Scenarios**:

1. **Given** an embedded or adaptor-backed accessor, **When** it is copy-constructed, **Then** the destination contains an independent embedded snapshot of the current value.
2. **Given** an embedded accessor, **When** it is move-constructed, **Then** the destination receives the same embedded value.
3. **Given** an adaptor-backed accessor, **When** it is move-constructed, **Then** ownership of the adaptor transfers to the destination.
4. **Given** an embedded destination accessor, **When** another accessor is assigned to it, **Then** the destination's embedded value becomes the other's current value.
5. **Given** an adaptor-backed destination accessor, **When** another accessor is assigned to it, **Then** the destination adaptor receives the other's current value through its update operation.
6. **Given** a read-only destination accessor, **When** assignment is attempted, **Then** assignment is rejected with the required read-only diagnostic.
7. **Given** a read-only accessor, **When** it is copied, **Then** the destination is an independent, mutable snapshot; when it is moved, **Then** the destination remains read-only.

---

### User Story 4 - Select the correct accessor from a type (Priority: P2)

A library consumer asks an access-level type which accessor applies and receives a distinct identifier for signed and unsigned integers, local and zoned times, and local and zoned date-times.

**Why this priority**: Correct identifiers prevent an invalid accessor/adaptor pair from being selected before the value is opened.

**Independent Test**: Request the identifier from every fully specified integer, time, and date-time type variant, and confirm the identifier and display name match the refined mapping.

**Acceptance Scenarios**:

1. **Given** a signed access-level integer type, **When** its accessor identifier is requested, **Then** it reports `Int`.
2. **Given** an unsigned access-level integer type, **When** its accessor identifier is requested, **Then** it reports `UInt`.
3. **Given** an access-level local time, **When** its accessor identifier is requested, **Then** it reports `Time`; for an access-level zoned time, it reports `ZonedTime`.
4. **Given** an access-level local date-time, **When** its accessor identifier is requested, **Then** it reports `DateTime`; for an access-level zoned date-time, it reports `ZonedDateTime`.
5. **Given** compare-level types or categories, **When** their identifiers are requested, **Then** no identifier is present, as established in Phase 3.

### Edge Cases

- A signed integer update is below the minimum or above the maximum representable by the accessor's integer type: the update is rejected and the existing value remains unchanged.
- An unsigned integer update is above the maximum representable by the accessor's integer type: the update is rejected and the existing value remains unchanged.
- A floating-point update cannot fit within the range represented by the accessor's float type: the update is rejected and the existing value remains unchanged.
- A floating-point update is NaN, positive infinity, or negative infinity: the update is rejected as out of range and the existing value remains unchanged.
- An adaptor read or update reports a failure: the accessor propagates that failure unchanged and does not guarantee the provider value's state after a failed update.
- A consumer attempts to construct an adaptor-backed accessor with a compare-level type: construction fails with the type-specific level diagnostic before the accessor becomes usable.
- A consumer attempts to construct an adaptor-backed accessor with a null adaptor: construction fails with the diagnostic "Adaptor must not be null." before the accessor becomes usable.
- A consumer attempts to construct an `Int` with an unsigned integer type or a `UInt` with a signed integer type: construction fails with the corresponding signedness diagnostic before the accessor becomes usable.
- A read-only accessor is assigned to, has `set` called on it, or is updated through another concrete update method: the attempted update fails with the same read-only diagnostic.
- A copy is made from an adaptor-backed accessor whose provider later changes the value: the copied accessor continues to hold the value observed at copy time.
- Assignment updates the destination according to the destination's storage mode; it does not transfer the source adaptor.
- A moved-from adaptor-backed accessor has no provider handle available to access; no value access through that source accessor is defined by this feature.
- A new identifier is requested by name or converted to its display name: the stable identifier name corresponds exactly to its declared enumeration member.

## Requirements *(mandatory)*

### Functional Requirements

**Accessor identifier refinement**

- **FR-001**: The existing `Integer` accessor identifier MUST be renamed to `Int`, preserving its place immediately after `Boolean`.
- **FR-002**: The accessor identifier list MUST add `UInt` immediately after `Int` and before `Float`.
- **FR-003**: The accessor identifier list MUST add `ZonedTime` immediately after `Time` and before `DateTime`.
- **FR-004**: The accessor identifier list MUST add `ZonedDateTime` immediately after `DateTime` and before `YearToMonthDuration`.
- **FR-005**: The complete ordered identifier sequence MUST be `Boolean`, `Int`, `UInt`, `Float`, `Decimal`, `ByteString`, `Utf8String`, `Date`, `Time`, `ZonedTime`, `DateTime`, `ZonedDateTime`, `YearToMonthDuration`, `DayToSecondDuration`, `List`, `Set`, `Map`, and `Sequence`.
- **FR-006**: Access-level signed integer types MUST report `Int`; access-level unsigned integer types MUST report `UInt`.
- **FR-007**: Access-level local time types MUST report `Time`; access-level zoned time types MUST report `ZonedTime`.
- **FR-008**: Access-level local date-time types MUST report `DateTime`; access-level zoned date-time types MUST report `ZonedDateTime`.

**Shared accessor contract**

- **FR-009**: The library MUST provide a common accessor base for all concrete value accessors.
- **FR-010**: The common accessor MUST expose its associated data type and indicate whether updates are prohibited.
- **FR-011**: A consumer MUST be able to place an accessor permanently into read-only mode. Once enabled, read-only mode MUST not be reversible.
- **FR-012**: Every concrete update operation, including value assignment, MUST reject updates while an accessor is read-only and report exactly `Unable to update a read-only value.`

**Value storage modes**

- **FR-013**: A concrete accessor MUST use either embedded 64-bit value storage or one provider adaptor; it MUST not use both simultaneously.
- **FR-014**: An accessor MUST use embedded storage when constructed directly from an initial numeric value whose size fits in 64 bits.
- **FR-015**: An accessor MUST retain exclusive ownership of its provider adaptor when constructed in provider-backed mode.
- **FR-016**: Provider-backed construction MUST select provider storage when the consumer supplies a valid adaptor and access-level type.

**Int accessor**

- **FR-017**: The `Int` accessor MUST expose its associated data type as an access-level signed integer type.
- **FR-018**: Constructing `Int` from a signed 64-bit initial value MUST create embedded storage and associate it with the predefined 64-bit signed integer type.
- **FR-019**: Constructing `Int` from an integer adaptor and an integer type MUST use provider-backed storage, report `Integer type must be access level.` if the type is not access-level, report `Integer type must be signed.` if the type is unsigned, and report `Adaptor must not be null.` if the adaptor is null.
- **FR-020**: Copy construction of `Int` MUST preserve the source's integer type, read the source value, and create an independent, mutable embedded snapshot.
- **FR-021**: Move construction of `Int` MUST preserve the source's integer type and read-only state, and either copy an embedded source value or transfer the provider adaptor from a provider-backed source.
- **FR-022**: `Int` MUST support no-argument construction neither by default nor by implicit initialization.
- **FR-023**: `Int` MUST support value comparisons for equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- **FR-024**: Assigning to an embedded `Int` MUST replace its embedded value; assigning to a provider-backed `Int` MUST update its existing adaptor. Assignment MUST retain the destination's type and storage mode.
- **FR-025**: `Int` MUST not support move assignment.
- **FR-026**: Setting an `Int` MUST reject values outside its integer type's minimum and maximum range with the diagnostic `Value {} is out of {} storage range of {} to {}.`, substituting the attempted value, storage name, minimum, and maximum.
- **FR-027**: A valid `Int` update MUST either replace the embedded value or pass the accessor's integer type and requested value to its adaptor. A provider failure MUST be propagated unchanged, with no guarantee that the provider rolled back its update.
- **FR-028**: Reading an `Int` MUST return the embedded value or delegate to its adaptor with the accessor's integer type. A provider read failure MUST be propagated unchanged.

**Int adaptor**

- **FR-029**: The `Int` adaptor contract MUST require an implementation to update a value from an integer type and signed 64-bit value.
- **FR-030**: The `Int` adaptor contract MUST require an implementation to return a signed 64-bit value for a supplied integer type.

**UInt accessor**

- **FR-031**: The `UInt` accessor MUST expose its associated data type as an access-level unsigned integer type.
- **FR-032**: Constructing `UInt` from an unsigned 64-bit initial value MUST create embedded storage and associate it with the predefined 64-bit unsigned integer type.
- **FR-033**: Constructing `UInt` from an unsigned integer adaptor and an integer type MUST use provider-backed storage, report `Integer type must be access level.` if the type is not access-level, report `Integer type must be unsigned.` if the type is signed, and report `Adaptor must not be null.` if the adaptor is null.
- **FR-034**: Copy construction of `UInt` MUST preserve the source's integer type, read the source value, and create an independent, mutable embedded snapshot.
- **FR-035**: Move construction of `UInt` MUST preserve the source's integer type and read-only state, and either copy an embedded source value or transfer the provider adaptor from a provider-backed source.
- **FR-036**: `UInt` MUST support no-argument construction neither by default nor by implicit initialization.
- **FR-037**: `UInt` MUST support value comparisons for equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- **FR-038**: Assigning to an embedded `UInt` MUST replace its embedded value; assigning to a provider-backed `UInt` MUST update its existing adaptor. Assignment MUST retain the destination's type and storage mode.
- **FR-039**: `UInt` MUST not support move assignment.
- **FR-040**: Setting a `UInt` MUST reject values above its integer type's maximum with the diagnostic `Value {} is out of {} storage range of 0 to {}.`, substituting the attempted value, storage name, and maximum.
- **FR-041**: A valid `UInt` update MUST either replace the embedded value or pass the accessor's integer type and requested value to its adaptor. A provider failure MUST be propagated unchanged, with no guarantee that the provider rolled back its update.
- **FR-042**: Reading a `UInt` MUST return the embedded value or delegate to its adaptor with the accessor's integer type. A provider read failure MUST be propagated unchanged.

**UInt adaptor**

- **FR-043**: The `UInt` adaptor contract MUST require an implementation to update a value from an integer type and unsigned 64-bit value.
- **FR-044**: The `UInt` adaptor contract MUST require an implementation to return an unsigned 64-bit value for a supplied integer type.

**Float accessor**

- **FR-045**: The `Float` accessor MUST expose its associated data type as an access-level float type.
- **FR-046**: Constructing `Float` from a 64-bit floating-point initial value MUST create embedded storage and associate it with the predefined 64-bit float type.
- **FR-047**: Constructing `Float` from a float adaptor and a float type MUST use provider-backed storage, report `Float type must be access level.` if the type is not access-level, and report `Adaptor must not be null.` if the adaptor is null.
- **FR-048**: Copy construction of `Float` MUST preserve the source's float type, read the source value, and create an independent, mutable embedded snapshot.
- **FR-049**: Move construction of `Float` MUST preserve the source's float type and read-only state, and either copy an embedded source value or transfer the provider adaptor from a provider-backed source.
- **FR-050**: `Float` MUST support no-argument construction neither by default nor by implicit initialization.
- **FR-051**: `Float` MUST support value comparisons for equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- **FR-052**: Assigning to an embedded `Float` MUST replace its embedded value; assigning to a provider-backed `Float` MUST update its existing adaptor. Assignment MUST retain the destination's type and storage mode.
- **FR-053**: `Float` MUST not support move assignment.
- **FR-054**: Setting a `Float` MUST reject values outside its float type's representable finite range, including NaN, positive infinity, and negative infinity, with the diagnostic `Value {} is out of {} storage range of {} to {}.`, substituting the attempted value, storage name, minimum, and maximum.
- **FR-055**: A valid `Float` update MUST either replace the embedded value or pass the accessor's float type and requested value to its adaptor. A provider failure MUST be propagated unchanged, with no guarantee that the provider rolled back its update.
- **FR-056**: Reading a `Float` MUST return the embedded value or delegate to its adaptor with the accessor's float type. A provider read failure MUST be propagated unchanged.

**Float adaptor**

- **FR-057**: The `Float` adaptor contract MUST require an implementation to update a value from a float type and 64-bit floating-point value.
- **FR-058**: The `Float` adaptor contract MUST require an implementation to return a 64-bit floating-point value for a supplied float type.

**Preserved behavior**

- **FR-059**: Existing behavior for data types, categories, descriptions, compatibility, predefined types, and non-refined accessor identifier mappings MUST remain unchanged.

### Key Entities

- **Accessor**: The common value-access abstraction. It retains an associated data type, exposes read-only state, and supports a permanent transition to read-only mode.
- **Concrete Numeric Accessor**: A signed integer, unsigned integer, or floating-point value interface. It performs range validation and uses either embedded storage or a provider adaptor.
- **Adaptor**: A provider-defined contract for reading and updating one concrete numeric kind with its associated data type.
- **Accessor Identifier**: The stable selector that links an access-level data type to its corresponding accessor and adaptor family.
- **Integer Type**: The existing data type carrying signedness and storage width, which also determines whether integer values must use `Int` or `UInt`.
- **Float Type**: The existing data type carrying storage width and representable range for floating-point values.
- **Embedded Storage**: The accessor-owned 64-bit representation used when a concrete numeric value is initialized directly.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: 100% of signed integer, unsigned integer, and 64-bit floating-point accessors constructed from direct initial values read and write their values without allocating provider storage.
- **SC-002**: 100% of reads and valid updates on provider-backed numeric accessors reach the matching adaptor exactly once with the accessor's unchanged data type.
- **SC-003**: All invalid out-of-range updates, including NaN and positive or negative infinity for floating-point accessors, are rejected with the required diagnostic, leave the prior value unchanged, and produce zero provider update calls.
- **SC-004**: 100% of attempted updates on read-only accessors are rejected with the exact required diagnostic and leave the prior value unchanged.
- **SC-005**: Copy construction produces an independent, mutable value snapshot for 100% of tested embedded and provider-backed numeric accessors; later source changes do not alter the copied value.
- **SC-006**: Move construction transfers 100% of provider-backed adaptor ownership, preserves 100% of embedded values, and preserves the source's read-only state in the destination.
- **SC-007**: Every supported numeric comparison produces the same result as direct comparison of the represented values across equal, lower, and higher test pairs.
- **SC-008**: All supported access-level signed integer, unsigned integer, local/zoned time, and local/zoned date-time types select the refined identifier in 100% of tests.
- **SC-009**: The existing automated checks for type identity, levels, descriptions, compatibility, predefined types, and previous accessor mappings continue to pass without semantic regressions.
- **SC-010**: 100% of constructions with a null adaptor fail with the exact required diagnostic before an unusable accessor can be observed.
- **SC-011**: 100% of `Int` constructions with unsigned types and `UInt` constructions with signed types fail with the exact signedness diagnostic before an unusable accessor can be observed.
- **SC-012**: 100% of provider read and update failures reach the caller unchanged; no test assumes rollback after a failed provider update.

## Assumptions

- This phase provides accessors and adaptors only for signed integer, unsigned integer, and floating-point values. Accessors for the remaining existing data types will be added in a later phase.
- Direct numeric construction always has an initial value, so it uses embedded storage; provider-backed construction requires an adaptor and an access-level data type.
- Provider-backed construction requires a non-null adaptor.
- The access-level type supplied to a concrete adaptor constructor must correspond to the concrete accessor's signedness. The constructor rejects unlike integer type and accessor pairings, and the Phase 3 accessor identifier remains the normal selection mechanism.
- Integer and float type-level errors use the existing exception-based validation style and the exact diagnostics stated in this specification.
- A copied accessor is deliberately detached from the source provider and stores the observed value in embedded form.
- A copied accessor is mutable even when its source was read-only; a moved accessor preserves the source's read-only state.
- A moved-from provider-backed accessor does not provide defined value-access behavior and must not be reused by consumers.
- Range validation occurs before provider delegation, preventing an invalid value from reaching a provider.
- Adaptor failures are provider-owned and are propagated unchanged. The accessor does not translate, suppress, retry, or roll back provider operations.
- Existing identifier values for members after the inserted identifiers may change their numeric position; consumers must select identifiers by declared member and display name rather than by stored numeric position.
- Floating-point behavior follows the existing 32-bit or 64-bit finite representable ranges established by the float type. NaN, positive infinity, and negative infinity are not valid values.

## Out of Scope

- Accessors or adaptors for Boolean, Decimal, strings, temporal values, durations, collections, or categories.
- Creation or management of concrete data providers; providers and their persistence behavior are a later phase.
- New data types, properties, compatibility rules, or descriptions.
- Changes to the ownership and narrowing behavior established in Phase 3.
