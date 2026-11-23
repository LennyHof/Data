# Feature Specification: Phase 3 Type System Refinements

**Feature Branch**: `005-phase3-type-refinements`

**Created**: 2026-11-20

**Status**: Draft

**Input**: User description: "Use the existing implementation and additional requirements listed in Phase3Specify.md to generate the specification." (Phase 3: type inheritance, unified descriptor cache, concrete factory results, shared-pointer `as`, and accessor IDs.)

## Overview

Phase 3 restructures the Data library's type system in preparation for including values of concrete access-level data types in later phases. Today, a type object contains either a data type or a data type category through exclusive ownership. This containment shape has been found not to fit how value accessors will consume concrete data types. This phase makes data types and categories specializations of the common type abstraction, so a general type reference can be safely narrowed to the specific kind it really is. It also unifies duplicated description caching, makes creation functions hand back the specific kind they create, updates the narrowing operation to return a shareable handle, and adds an accessor identifier that guides users of access-level data types to the correct accessor/adaptor pair defined in a later phase.

All externally observable behavior established in earlier phases — identity, levels, properties, descriptions, compatibility rules, value comparability, and predefined types — is preserved.

## Clarifications

### Session 2026-11-20

- Q: When a consumer narrows a general type handle, which target kinds must the narrowing operation accept? → A: Any level of the hierarchy, including intermediate abstractions (data type, category, primitive, composite).
- Q: Should the predefined-type accessors also return shareable handles to the concrete kind, like the creation functions do? → A: Yes — predefined accessors return concrete-kind handles, consistent with creation functions.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Work with the concrete kind a factory creates (Priority: P1)

A library consumer creates a specific data type or category through its creation function and immediately uses the specific kind's own operations (for example, reading a string type's encoding or a duration type's unit group) without any conversion step, while still being able to pass the same handle anywhere a general type is accepted.

**Why this priority**: This is the structural foundation of the phase. Making data types and categories specializations of the common type abstraction is a prerequisite for every other change in this phase and for value accessors in later phases.

**Independent Test**: Create each supported data type and category through its creation function; confirm the result exposes both the specific kind's operations and all general type operations (identity, level, description, compatibility, value comparability) with results identical to the previous phase.

**Acceptance Scenarios**:

1. **Given** a consumer creates a string type with UTF-8 encoding through its creation function, **When** they receive the result, **Then** they can read the encoding property directly from the result without any conversion.
2. **Given** a consumer creates any data type or category through its creation function, **When** they pass the result where a general type is required (for example, as a collection element type or in a compatibility check), **Then** it is accepted and behaves exactly as in the previous phase.
3. **Given** any data type or category, **When** its description is requested repeatedly, **Then** the same complete description text is returned each time and is built only once.
4. **Given** any predefined type (for example, the predefined unconstrained Boolean or the predefined Numeric category), **When** it is retrieved, **Then** its identity, level, description, and compatibility behavior are unchanged from the previous phase.

---

### User Story 2 - Narrow a general type to its specific kind (Priority: P2)

A library consumer who holds a general type handle (for example, a collection's element type) narrows it to the specific data type or category it actually is, receiving a shareable handle to that specific kind that they can retain, copy, and pass onward independently of the original handle.

**Why this priority**: Value accessors and other downstream consumers receive general type handles and must obtain shareable handles to the specific kinds. Without this, the inheritance restructure delivers no consumer-visible benefit.

**Independent Test**: For each supported data type and category, narrow a general handle to the matching specific kind and confirm a usable shareable handle is returned; attempt a mismatched narrowing and confirm the documented failure.

**Acceptance Scenarios**:

1. **Given** a general type handle that actually refers to an integer type, **When** the consumer narrows it to the integer type kind, **Then** they receive a shareable read-only handle to that integer type.
2. **Given** a shareable handle obtained by narrowing, **When** the original general handle is released, **Then** the narrowed handle remains valid and usable.
3. **Given** a general type handle that actually refers to a list type, **When** the consumer attempts to narrow it to a set type, **Then** the operation fails with an error that names both the actual kind and the requested kind.
4. **Given** a general type handle that refers to a category, **When** the consumer narrows it to that category's kind, **Then** they receive a shareable read-only handle to that category.

---

### User Story 3 - Discover the correct accessor for an access-level data type (Priority: P3)

A library consumer inspects a data type to learn which accessor identifier applies to it. Access-level data types report exactly one accessor identifier, determined by their kind and, where relevant, their property values. Types that are not at the access level report no accessor identifier.

**Why this priority**: The accessor identifier prepares for the accessor/adaptor pairs of a later phase. It is valuable guidance but depends on the restructured hierarchy and does not block the other stories.

**Independent Test**: Create each access-level data type listed in the mapping table and confirm it reports the mapped accessor identifier; create compare-level types and categories and confirm they report none.

**Acceptance Scenarios**:

1. **Given** an access-level Boolean, Integer, Float, Decimal, Date, Time, or DateTime data type, **When** its accessor identifier is requested, **Then** the identifier matching its kind in the mapping table is returned.
2. **Given** an access-level String data type with Byte encoding, **When** its accessor identifier is requested, **Then** the ByteString identifier is returned; with UTF-8 encoding, the Utf8String identifier is returned.
3. **Given** an access-level Duration data type with the year-to-month unit group, **When** its accessor identifier is requested, **Then** the YearToMonthDuration identifier is returned; with the day-to-second unit group, the DayToSecondDuration identifier is returned.
4. **Given** an access-level List, Set, Map, or Sequence data type, **When** its accessor identifier is requested, **Then** the identifier matching its kind is returned.
5. **Given** a compare-level data type (for example, a String without encoding) or any category, **When** its accessor identifier is requested, **Then** no identifier is present.

---

### Edge Cases

- A general type handle is narrowed to a kind that does not match its actual content: the operation fails with an error naming the actual and the requested kinds (behavior carried forward from the previous phase).
- A data type is narrowed to a category kind, or a category to a data type kind: the mismatch failure applies equally, including narrowing to an intermediate abstraction the type does not belong to (for example, a category narrowed to the data type abstraction).
- A general type handle is narrowed to an intermediate abstraction it does belong to (for example, an integer type narrowed to the data type abstraction): the operation succeeds and returns a shareable read-only handle at that level.
- A compare-level data type (unspecified properties) is asked for its accessor identifier: none is present, because the identifier exists only at the access level.
- A category is asked for its accessor identifier: none is present; categories are always compare-level.
- A narrowed shareable handle outlives all other handles to the same type: the type remains valid until the last handle is released.
- Descriptions requested concurrently or repeatedly after the restructure: exactly one cached description per type object, with text identical to the previous phase.
- Existing consumers that stored general type handles from creation functions: a handle to a specific kind remains usable everywhere a general type handle is accepted.

## Requirements *(mandatory)*

### Functional Requirements

**Type hierarchy**

- **FR-001**: The library MUST make the data type abstraction and the data type category abstraction specializations of the common type abstraction, so every data type and every category *is a* type.
- **FR-002**: The common type abstraction MUST no longer own a separate contained data type or category; the shared state and behavior (identity, level, description, value comparability, compatibility entry points) MUST be provided once by the common abstraction and specialized where behavior differs.
- **FR-003**: A handle to any specific data type or category MUST be usable wherever a general type handle is accepted (element types, compatibility checks, descriptions), with behavior identical to the previous phase.
- **FR-004**: General type consumers MUST be able to narrow a general type handle to any level of the type hierarchy the type actually belongs to — a concrete kind (for example, an integer type or the Numeric category) or an intermediate abstraction (data type, category, primitive, composite).

**Descriptor cache**

- **FR-005**: The description cache MUST exist exactly once per type object, owned by the common type abstraction, replacing the separate caches previously held by the data type and category abstractions.
- **FR-006**: Description text, its build-once behavior, and its reuse on later requests MUST be unchanged from the previous phase for every supported type and category.

**Creation functions**

- **FR-007**: Every creation function for a concrete data type or category MUST return a shareable read-only handle to the concrete kind it creates, rather than a handle to the general type abstraction.
- **FR-008**: Results of creation functions MUST remain immutable and MUST continue to circulate as shared handles; all construction validation rules and diagnostics from earlier phases MUST be preserved.
- **FR-009**: Predefined types MUST remain available with unchanged identity, properties, level, and description. Their accessors MUST return shareable read-only handles to the concrete kind, consistent with the creation functions, and those handles MUST be usable wherever a general type handle is accepted.

**Narrowing ("as")**

- **FR-010**: The narrowing operation MUST return a shareable handle to the read-only concrete kind instead of a plain reference, so the result can be retained and passed onward independently.
- **FR-011**: A narrowed handle MUST keep the underlying type alive: it remains valid even after every other handle to that type is released.
- **FR-012**: Narrowing to a kind that does not match the actual content MUST fail with an error that names both the actual kind and the requested kind, as in the previous phase.

**Accessor identifier**

- **FR-013**: The library MUST define a fixed enumeration of accessor identifiers with exactly these members: Boolean, Integer, Float, Decimal, ByteString, Utf8String, Date, Time, DateTime, YearToMonthDuration, DayToSecondDuration, List, Set, Map, Sequence.
- **FR-014**: The common type abstraction MUST expose an optional accessor identifier. Each concrete data type MUST determine and set it at construction time; it MUST never change afterward.
- **FR-015**: A data type MUST carry an accessor identifier only when it is at the access level. Compare-level data types and all categories MUST carry none.
- **FR-016**: Access-level data types MUST map to accessor identifiers exactly as follows:

  | Type     | Property condition           | Accessor identifier |
  |----------|------------------------------|---------------------|
  | Boolean  |                              | Boolean             |
  | Integer  |                              | Integer             |
  | Float    |                              | Float               |
  | Decimal  |                              | Decimal             |
  | String   | encoding = Byte              | ByteString          |
  | String   | encoding = UTF-8             | Utf8String          |
  | Date     |                              | Date                |
  | Time     |                              | Time                |
  | DateTime |                              | DateTime            |
  | Duration | unit group = year-to-month   | YearToMonthDuration |
  | Duration | unit group = day-to-second   | DayToSecondDuration |
  | List     |                              | List                |
  | Set      |                              | Set                 |
  | Map      |                              | Map                 |
  | Sequence |                              | Sequence            |

**Preserved behavior**

- **FR-017**: All externally observable behavior defined in earlier phases — type identity, level computation, property storage and validation, description content, compatibility rules and diagnostics, and value comparability — MUST remain unchanged except for the handle shapes explicitly changed by this phase.

### Key Entities

- **Type**: The common abstraction for all types. Provides identity, level, the single cached description, value comparability, compatibility checking, narrowing to a specific kind, and the optional accessor identifier.
- **Data Type**: A specialization of Type for primitive and composite data types. Determines its accessor identifier at construction when it is access-level.
- **Data Type Category**: A specialization of Type representing a nonempty set of data type kinds. Always compare-level; never carries an accessor identifier.
- **Accessor Identifier**: A value from a fixed enumeration that names the accessor/adaptor pair (defined in a later phase) appropriate for an access-level data type.
- **Creation Functions**: Per-kind functions that validate inputs and return shareable read-only handles to the concrete kind they create.
- **Predefined Types**: The library's ready-made type instances (for example, unconstrained Boolean, byte-encoded String, year-to-month Duration, the categories), carried forward unchanged.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: 100% of concrete data type and category creation functions return the specific kind they create, allowing consumers to use kind-specific operations with zero conversion steps.
- **SC-002**: Every access-level data type listed in the mapping table reports exactly the mapped accessor identifier; zero compare-level types or categories report one.
- **SC-003**: Narrowing a general type handle succeeds for all 16 supported kinds when the kind matches, returns a handle that remains valid after all other handles are released, and fails with a both-kinds-named error for 100% of mismatched requests.
- **SC-004**: All behavior checks from earlier phases (identity, levels, properties, descriptions, compatibility, value comparability, predefined types) pass unchanged after the restructure, apart from updates that only reflect the new handle shapes.
- **SC-005**: Each type object builds its description exactly once regardless of how many times it is requested.

## Assumptions

- The accessor identifier is present exactly when a data type is at the access level; the mapping table's property conditions (String encoding, Duration unit group) are the properties that distinguish identifiers within a kind. A String without an encoding or a Duration without a unit group is compare-level and therefore has no accessor identifier.
- Categories never carry an accessor identifier because categories are always compare-level.
- The mismatch behavior of the narrowing operation remains an error (exception) naming the actual and requested kinds, carried forward from Phase 2, rather than returning an empty handle.
- The general type abstraction is no longer constructed directly by consumers; types come into existence only through the per-kind creation functions and predefined-type accessors.
- "Strng" and the malformed Boolean row in the input mapping table are typographical; the intended entries are String (encoding = Byte → ByteString) and Boolean → Boolean, as reflected in FR-016.
- Existing consumers (including the test suite) will be updated mechanically where handle shapes changed (creation-function results and narrowing results); no semantic behavior change is expected beyond those shapes.
- The AccessorID enumeration contains exactly the identifiers listed in FR-013; accessor/adaptor pairs themselves are out of scope for this phase.

## Out of Scope

- Value accessors and adaptors (later phase); this phase only adds the identifier that selects them.
- Any change to compatibility rules, level computation, property validation, or description content.
- New data types, categories, or properties.
