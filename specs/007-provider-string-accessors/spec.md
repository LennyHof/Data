# Feature Specification: Provider String Accessors

**Feature Branch**: `007-provider-string-accessors`

**Created**: 2026-12-23

**Status**: Draft

**Input**: User description: "Use the existing implementation and additional requirements listed in Phase6Specify.md to generate the specification."

## Overview

Phase 6 introduces provider-backed byte and UTF-8 string values, a provider factory contract, and a stateless default provider. It extends the existing accessor and `Value` conventions so string data can be read and updated through either externally supplied storage adaptors or temporary storage owned by the library.

`ByteString` and `Utf8String` represent values of access-level string data types. They retain the exact type, validate the type and configured storage boundary, and delegate reads and updates to a matching adaptor. Each string accessor supports value comparison, independent copy snapshots, ownership transfer, and copy assignment without changing the destination type or storage owner.

The provider abstraction allows additional data-source integrations to supply string adaptors while keeping the library's public value contract unchanged. The default provider creates in-memory adaptors for ordinary use and for initial `Value` construction. This phase adds string views to `Value` construction and adds both string accessor kinds to `Value` copying, type-directed construction, assignment, and `as` access.

## Clarifications

### Session 2026-12-23

- Q: Which feature identifier should be canonical for this specification? → A: `007-provider-string-accessors`

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Use byte and UTF-8 string values (Priority: P1)

A library consumer creates, reads, updates, compares, copies, and assigns byte or UTF-8 string values while the accessor enforces the exact encoding, level, and storage contract of its associated string type.

**Why this priority**: String accessors are the core user-visible capability of this phase and must be usable independently of provider implementation details.

**Independent Test**: Construct each accessor from supported access-level string types, perform boundary-valid and invalid updates, compare values, copy and move accessors, and verify type, storage, and observable value behavior.

**Acceptance Scenarios**:

1. **Given** an access-level byte string type, **When** a consumer constructs a `ByteString` with only that type, **Then** the accessor retains the exact type and obtains a byte-string adaptor from the default provider.
2. **Given** an access-level UTF-8 string type, **When** a consumer constructs a `Utf8String` with only that type, **Then** the accessor retains the exact type and obtains a UTF-8-string adaptor from the default provider.
3. **Given** a valid string within the configured storage boundary, **When** it is assigned to a string accessor, **Then** the new value can be read back without changing the accessor's type.
4. **Given** a string larger than a fixed size or fixed capacity, **When** assignment is attempted, **Then** assignment is rejected before the adaptor is updated and the previous value remains observable.
5. **Given** two string accessors of the same kind, **When** they are compared, **Then** equality and ordering are determined by their current values.
6. **Given** a source string accessor, **When** it is copy-constructed or copy-assigned, **Then** the destination contains an independent observable copy while retaining its intended type and storage owner.
7. **Given** a provider-backed string accessor, **When** it is move-constructed, **Then** the destination transfers both type and adaptor ownership without reading or copying the source provider state.

---

### User Story 2 - Connect external data sources through providers (Priority: P1)

A library or data-source integrator supplies a provider that creates string adaptors so existing accessors can operate on external storage without changing the `ByteString` or `Utf8String` public value behavior.

**Why this priority**: The provider contract is the extension point that enables databases and other external data sources to participate in the Data library.

**Independent Test**: Implement a provider in a test, request byte and UTF-8 adaptors, pass a custom adaptor to each accessor, and verify that reads, updates, and failures are delegated exactly once.

**Acceptance Scenarios**:

1. **Given** a provider contract implementation, **When** a byte-string adaptor is requested for a string type, **Then** the provider returns exclusive ownership of a byte adaptor.
2. **Given** a provider contract implementation, **When** a UTF-8-string adaptor is requested for a string type, **Then** the provider returns exclusive ownership of a UTF-8 adaptor.
3. **Given** a valid access-level string type and a non-null matching adaptor, **When** an accessor is constructed, **Then** the accessor delegates subsequent reads and valid writes through that adaptor with the exact stored type.
4. **Given** an adaptor failure, **When** an accessor delegates a read or valid update, **Then** the original failure propagates without being replaced by an accessor-specific error.
5. **Given** a null adaptor or mismatched string type, **When** accessor construction is attempted, **Then** construction is rejected before a usable accessor exists.

---

### User Story 3 - Use the default provider without setup (Priority: P1)

An ordinary consumer creates a string accessor or `Value` without selecting a provider and receives temporary in-memory string storage initialized according to the string type.

**Why this priority**: A no-setup path is required for normal application use and makes provider-backed design transparent to callers.

**Independent Test**: Obtain the default provider repeatedly and across concurrent contexts, create default adaptors for every supported storage mode, and verify initialization, reads, writes, and object identity.

**Acceptance Scenarios**:

1. **Given** repeated access to the default provider, **When** consumers obtain it, **Then** they observe one predefined stateless provider object suitable for use without synchronization.
2. **Given** a byte string type using Fixed Size storage, **When** its default adaptor is created, **Then** the temporary storage starts at the configured fixed size.
3. **Given** a byte or UTF-8 string type using Fixed Capacity or Initial Capacity storage, **When** its default adaptor is created, **Then** the temporary storage reserves the configured initial capacity.
4. **Given** Variable Size storage, **When** a default adaptor is created, **Then** temporary storage starts empty and remains capable of valid growth.
5. **Given** a string `Value` constructed from a C++ string view, **When** the caller reads through the matching accessor, **Then** the resulting value is an independent in-memory value with the predefined matching string type.

---

### User Story 4 - Store and inspect string values through Value (Priority: P1)

A consumer uses the existing `Value` abstraction for byte and UTF-8 strings just as it already does for supported numeric values.

**Why this priority**: Extending `Value` makes string values participate in a single uniform abstraction for generic data handling.

**Independent Test**: Construct, copy, move, assign, and narrow `Value` objects containing both string kinds, then verify unsupported or mismatched operations are rejected before state changes.

**Acceptance Scenarios**:

1. **Given** a `std::string_view`, **When** a `Value` is constructed from it, **Then** the value exposes the predefined byte string type and a `ByteString` accessor containing the supplied bytes.
2. **Given** a `std::u8string_view`, **When** a `Value` is constructed from it, **Then** the value exposes the predefined UTF-8 string type and a `Utf8String` accessor containing the supplied UTF-8 data.
3. **Given** an access-level byte or UTF-8 string type, **When** a `Value` is constructed from the type, **Then** it contains the matching string accessor and retains the exact supplied type.
4. **Given** a `Value` containing a string accessor, **When** it is copied, **Then** the copy has the same kind, type, and observable value with independent storage.
5. **Given** two string `Value` objects with the same accessor identifier, **When** one is copy-assigned to the other, **Then** the destination receives the source value while retaining its own type and storage owner.
6. **Given** a string `Value`, **When** the matching `as` accessor is requested, **Then** the exact contained accessor is returned; unlike-kind requests are rejected with the established `Value` diagnostic.
7. **Given** `Value` objects whose accessor identifiers differ, **When** copy assignment is attempted, **Then** assignment is rejected before either accessor is read or changed.

### Edge Cases

- A constructor receiving a null string type or null adaptor must fail before a usable accessor exists.
- A compare-level string type must not be accepted by either concrete string accessor.
- A byte string type supplied to `Utf8String`, or a UTF-8 string type supplied to `ByteString`, must be rejected with the encoding-specific diagnostic.
- A length exactly at a Fixed Size or Fixed Capacity boundary is valid; a length above that boundary is rejected before provider update delegation.
- Initial Capacity permits growth beyond the reserved amount; Variable Size imposes no configured string-length limit.
- A string type with UTF-8 encoding and Fixed Size storage remains invalid at type creation and therefore cannot reach a UTF-8 accessor.
- A custom adaptor may fail during `get` or `set`; the failure must propagate unchanged and no local fallback must be attempted.
- Copy assignment to a read-only destination must preserve the existing read-only failure behavior and leave its value unchanged.
- Self-assignment is valid and leaves the accessor or `Value` unchanged.
- A moved-from accessor or `Value` has no supported value-access guarantee.
- Empty views, embedded null bytes, and multi-byte UTF-8 sequences must be treated as data. String operations must not reject an empty value solely because a fixed bound exists, truncate at an embedded zero, or perform text conversion.

## Requirements *(mandatory)*

### Functional Requirements

**Provider contracts**

- **FR-001**: The library MUST define an abstract provider factory that can create concrete adaptors for supported data kinds.
- **FR-002**: The provider factory MUST initially create byte-string adaptors from a supplied string type and return exclusive ownership of the resulting adaptor.
- **FR-003**: The provider factory MUST initially create UTF-8-string adaptors from a supplied string type and return exclusive ownership of the resulting adaptor.
- **FR-004**: A provider contract implementation MUST be extensible for future adaptor kinds without changing the behavior of existing string accessors.
- **FR-005**: The library MUST expose one predefined stateless default provider through a `default_provider` operation that requires no caller setup and no thread synchronization.
- **FR-006**: The default provider's byte-string factory MUST create a default byte-string adaptor for the supplied type.
- **FR-007**: The default provider's UTF-8-string factory MUST create a default UTF-8-string adaptor for the supplied type.
- **FR-008**: Factory, adaptor read, and adaptor update failures MUST propagate to the caller unless the string accessor has an explicit validation failure that occurs first.

**Adaptor interfaces**

- **FR-009**: The byte-string adaptor contract MUST define an update operation accepting a string type and byte string view.
- **FR-010**: The byte-string adaptor contract MUST define a read operation accepting a string type and returning a byte string view.
- **FR-011**: The UTF-8-string adaptor contract MUST define an update operation accepting a string type and UTF-8 string view.
- **FR-012**: The UTF-8-string adaptor contract MUST define a read operation accepting a string type and returning a UTF-8 string view.
- **FR-013**: Concrete adaptors MUST be required to implement both read and update operations and MUST retain exclusive ownership by their caller.

**Default adaptor behavior**

- **FR-014**: The default byte-string adaptor MUST use temporary string storage and MUST be constructed with the exact supplied string type.
- **FR-015**: A default byte-string adaptor MUST resize temporary storage to the configured value for Fixed Size storage.
- **FR-016**: A default byte-string adaptor MUST reserve the configured capacity for Fixed Capacity or Initial Capacity storage.
- **FR-017**: A default byte-string adaptor MUST start Variable Size storage empty without a configured size or capacity.
- **FR-018**: A default UTF-8-string adaptor MUST use temporary UTF-8 string storage and MUST be constructed with the exact supplied string type.
- **FR-019**: A default UTF-8-string adaptor MUST reserve the configured capacity for Fixed Capacity or Initial Capacity storage.
- **FR-020**: A default UTF-8-string adaptor MUST start Variable Size storage empty without a configured capacity.
- **FR-021**: Default adaptors MUST direct byte and UTF-8 reads and updates to their temporary storage without transformation, truncation, or transcoding.

**ByteString accessor**

- **FR-022**: The library MUST provide a `ByteString` accessor derived from the common accessor contract with no no-argument constructor.
- **FR-023**: `ByteString` construction from a string type MUST reject a null or non-Access type with `String type must be access level.`
- **FR-024**: `ByteString` construction MUST reject a type whose encoding is not Byte with `String type encoding must be Byte.`
- **FR-025**: After type validation, `ByteString` construction from a type MUST request a byte-string adaptor from the default provider and retain the exact supplied type.
- **FR-026**: `ByteString` construction from a byte-string adaptor and string type MUST reject a null adaptor or null/non-Access type and MUST retain exclusive ownership of the valid adaptor.
- **FR-027**: Custom-adaptor construction MUST apply the same type-level and Byte-encoding validation as type-only construction.
- **FR-028**: Copy construction of `ByteString` MUST retain the source type, obtain a fresh byte-string adaptor from the default provider, and initialize it from the source accessor's current value.
- **FR-029**: Move construction of `ByteString` MUST transfer type and adaptor ownership and preserve read-only state without reading or copying provider state.
- **FR-030**: `ByteString` MUST support copy assignment through its update operation, including the existing read-only and storage-validation behavior, and MUST not support move assignment.
- **FR-031**: `ByteString::data_type` and `ByteString::string_type` MUST both expose the exact retained access-level string type.
- **FR-032**: `ByteString::set` MUST validate that the byte view does not exceed the configured fixed limit and MUST reject overflow before delegating to the adaptor.
- **FR-033**: For byte strings, Fixed Size and Fixed Capacity storage MUST impose their configured nonzero value as a maximum accepted length; Initial Capacity and Variable Size MUST permit growth beyond the initial reservation.
- **FR-034**: A valid `ByteString::set` call MUST delegate once to its adaptor with the exact stored type and byte view.
- **FR-035**: `ByteString::get` MUST delegate once to its adaptor with the exact stored type and MUST return the resulting byte view unchanged.
- **FR-036**: `ByteString` MUST provide equality, inequality, less-than, less-than-or-equal, greater-than, and greater-than-or-equal comparisons based on current values.

**Utf8String accessor**

- **FR-037**: The library MUST provide a `Utf8String` accessor derived from the common accessor contract with no no-argument constructor.
- **FR-038**: `Utf8String` construction from a string type MUST reject a null or non-Access type with `String type must be access level.`
- **FR-039**: `Utf8String` construction MUST reject a type whose encoding is not UTF-8 with `String type encoding must be Utf8.`
- **FR-040**: After type validation, `Utf8String` construction from a type MUST request a UTF-8-string adaptor from the default provider and retain the exact supplied type.
- **FR-041**: `Utf8String` construction from a UTF-8-string adaptor and string type MUST reject a null adaptor or null/non-Access type and MUST retain exclusive ownership of the valid adaptor.
- **FR-042**: The Phase 6 input phrase "unique pointer to a ByteString adaptor" for the `Utf8String` custom constructor is interpreted as a typographical error for a unique pointer to a `Utf8String` adaptor.
- **FR-043**: Custom-adaptor construction MUST apply the same type-level and UTF-8-encoding validation as type-only construction.
- **FR-044**: Copy construction of `Utf8String` MUST retain the source type, obtain a fresh UTF-8-string adaptor from the default provider, and initialize it from the source accessor's current value.
- **FR-045**: Move construction of `Utf8String` MUST transfer type and adaptor ownership and preserve read-only state without reading or copying provider state.
- **FR-046**: `Utf8String` MUST support copy assignment through its update operation, including the existing read-only and storage-validation behavior, and MUST not support move assignment.
- **FR-047**: `Utf8String::data_type` and `Utf8String::string_type` MUST both expose the exact retained access-level string type.
- **FR-048**: `Utf8String::set` MUST reject a value that exceeds the configured fixed capacity before delegating to the adaptor.
- **FR-049**: For UTF-8 strings, Fixed Capacity MUST impose its configured nonzero value as a maximum accepted byte length; Initial Capacity and Variable Size MUST permit growth beyond the initial reservation.
- **FR-050**: A valid `Utf8String::set` call MUST delegate once to its adaptor with the exact stored type and UTF-8 view.
- **FR-051**: `Utf8String::get` MUST delegate once to its adaptor with the exact stored type and MUST return the resulting UTF-8 view unchanged.
- **FR-052**: `Utf8String` MUST provide equality, inequality, less-than, less-than-or-equal, greater-than, and greater-than-or-equal comparisons based on current values.

**C++ string type mapping**

- **FR-053**: The generic `data_type_for` facility MUST map `std::string_view` to the predefined `byte_string()` data type.
- **FR-054**: The generic `data_type_for` facility MUST map `std::u8string_view` to the predefined `utf8_string()` data type.
- **FR-055**: Mapping MUST preserve the existing numeric mappings and MUST add only the two string-view mappings requested by this phase.

**Value integration**

- **FR-056**: `ByteString` MUST correspond to the `ByteString` accessor identifier, and `Utf8String` MUST correspond to the `Utf8String` accessor identifier.
- **FR-057**: `Value`'s supported accessor concept MUST admit `ByteString` and `Utf8String` in addition to the existing numeric accessors.
- **FR-058**: `Value` construction from `std::string_view` MUST select `ByteString`, use the predefined byte string type, and store the supplied byte view without conversion.
- **FR-059**: `Value` construction from `std::u8string_view` MUST select `Utf8String`, use the predefined UTF-8 string type, and store the supplied UTF-8 view without conversion.
- **FR-060**: `Value` construction from an access-level string data type MUST select the matching string accessor from the type's accessor identifier, retain the exact type, and use the default provider.
- **FR-061**: `Value` copy construction MUST inspect the accessor identifier and support independent copies of `ByteString` and `Utf8String` in addition to existing supported kinds.
- **FR-062**: `Value` copy assignment MUST support matching `ByteString` and matching `Utf8String` kinds by invoking the destination accessor's copy assignment.
- **FR-063**: Matching string `Value` assignment MUST retain the destination type and storage owner while assigning the source's observable value.
- **FR-064**: `Value::as` MUST expose `ByteString` or `Utf8String` only when the contained accessor identifier matches; unlike-kind requests MUST use the existing mismatch diagnostic.
- **FR-065**: `Value` MUST preserve its established move-construction behavior by transferring ownership of string accessors without copying provider state.
- **FR-066**: `Value` MUST continue to reject null, compare-level, unsupported, and mismatched types before a usable invalid value can be observed.
- **FR-067**: `Value` and string accessors MUST propagate read, update, and provider failures unchanged after explicit local validation succeeds.

**Preserved behavior and scope**

- **FR-068**: Both string accessors MUST preserve the existing common read-only behavior; updates to a read-only accessor MUST be rejected before adaptor delegation.
- **FR-069**: Copy construction of a provider-backed string accessor MUST create an independent snapshot through the default provider, not retain or copy the original external provider object.
- **FR-070**: The existing data type, storage, encoding, level, compatibility, description, numeric accessor, comparison, and predefined-type behavior MUST remain unchanged except where this phase explicitly extends it.
- **FR-071**: The string phase MUST not add Boolean, decimal, date, time, duration, collection, set, map, or sequence accessors or map their C++ values.
- **FR-072**: External providers MUST not require synchronization or mutation of the stateless default provider in order to use the existing string accessor interfaces.

### Key Entities *(include if feature involves data)*

- **Provider**: An extensible factory for obtaining data-specific adaptors while keeping value access independent of a backing data source.
- **Default Provider**: The predefined stateless provider that creates temporary in-memory string adaptors for ordinary use.
- **String Adaptor**: An exclusive-owner contract that reads and updates a byte or UTF-8 value for an exact string type.
- **Default Byte String Adaptor**: A temporary byte string store initialized according to Fixed Size, Fixed Capacity, Initial Capacity, or Variable Size storage.
- **Default UTF-8 String Adaptor**: A temporary UTF-8 string store initialized according to Fixed Capacity, Initial Capacity, or Variable Size storage.
- **ByteString Accessor**: The public value interface for an access-level Byte-encoded string type.
- **Utf8String Accessor**: The public value interface for an access-level UTF-8-encoded string type.
- **String Type**: The immutable type definition that supplies encoding, storage, level, comparison capability, and accessor identifier.
- **Value**: The existing exclusive owner of one initialized supported accessor, extended to include both string accessor kinds.
- **String View Mapping**: The correspondence from byte or UTF-8 C++ string views to their predefined access-level string data types.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: 100% of tested valid access-level Byte and UTF-8 string types produce the matching accessor with the exact original type.
- **SC-002**: 100% of tested null, compare-level, wrong-encoding, and null-adaptor constructor inputs are rejected before a usable accessor exists, with the specified diagnostics when one is required.
- **SC-003**: 100% of tested valid string updates below or at the configured fixed limit succeed, while every tested value above that limit fails before adaptor update delegation and leaves the previous value unchanged.
- **SC-004**: 100% of tested Initial Capacity and Variable Size string updates can grow beyond the initial reserved amount when the host allocation succeeds.
- **SC-005**: For every tested default adaptor, its initial size or reservation matches the supplied storage descriptor and round-trip reads preserve exact bytes, embedded null bytes, and UTF-8 byte sequences.
- **SC-006**: 100% of tested custom-adaptor reads and valid updates reach the matching adaptor exactly once with the exact accessor type.
- **SC-007**: 100% of tested copy constructions produce an independent observable snapshot; 100% of tested move constructions transfer provider ownership and read-only state without delegated reads.
- **SC-008**: 100% of matching string copy assignments retain the destination type and storage owner, while every unlike-kind `Value` assignment is rejected before either provider is read or updated.
- **SC-009**: The two new `data_type_for` mappings return `byte_string()` and `utf8_string()` respectively, and all existing numeric mapping checks continue to pass.
- **SC-010**: 100% of tested byte and UTF-8 `Value` constructions preserve the supplied value, inferred or supplied type, accessor kind, and direct `as` access.
- **SC-011**: Every existing automated check for data types, compatibility, numeric accessors, read-only behavior, ownership, comparison, and provider delegation continues to pass without regression.
- **SC-012**: A consumer can create and use a byte or UTF-8 `Value` through the default path without explicitly constructing, configuring, or naming a provider.

## Assumptions

- The phrase "`ByteString adaptor`" in the `Utf8String` custom-constructor requirement is a typographical error; the constructor takes a `Utf8String` adaptor.
- `std::string_view` denotes byte-oriented data and `std::u8string_view` denotes UTF-8-encoded code units for this phase; neither mapping performs encoding conversion.
- Fixed Size and Fixed Capacity are semantic upper bounds for accepted string values even though the default adaptor may pre-size or reserve storage for performance.
- Initial Capacity is a hint rather than a maximum; Variable Size has no type-defined length limit.
- Length and capacity checks for UTF-8 strings are measured in stored code units, not in Unicode scalar values or grapheme clusters.
- A UTF-8 string view is treated as already encoded data. This phase does not add malformed-sequence validation, normalization, collation, or locale-sensitive comparison.
- A copied provider-backed accessor is an independent default-provider snapshot, consistent with the existing concrete accessor copy contract.
- A copied read-only accessor is a mutable independent snapshot, consistent with existing concrete accessors; moved accessors retain read-only state.
- The exact mechanism for detecting allocation failure remains the standard failure behavior of the backing temporary storage; provider and allocation failures propagate unchanged.
- External provider support is part of the public extension contract, but database-specific implementations and persistence formats are out of scope.
- `Value` preserves all established numeric behavior, including diagnostics, assignment rules, read-only handling, and unsupported-kind rejection.
