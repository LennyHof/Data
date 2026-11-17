# Feature Specification: Phase 2 Type Usability and Expansion

**Feature Branch**: `[004-phase2-type-enhancements]`

**Created**: 2026-11-15

**Status**: Draft

**Input**: User description: "Use the existing implementation and additional requirements listed in #Phase2Specify.md to generate the specification. Preserve compatability with previously generated primitive and composite types."

## Clarifications

### Session 2026-11-15

- Q: When a required Duration specifies a resolution, which provided resolutions should satisfy that requirement? → A: Equal or finer resolution satisfies (e.g., required second accepts provided millisecond and rejects provided minute).
- Q: Must the numeric values of the existing Phase 1 type identifiers stay unchanged when the new identifiers are added? → A: Renumbering is allowed; only stable identifier names and observable behavior must be preserved, with identifiers following the new listed order.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Preserve Existing Type Behavior (Priority: P1)

A consumer of the type system needs types created using the existing primitive and composite types to remain identifiable and behave as before after the type system expands.

**Why this priority**: Existing data definitions and compatibility decisions must remain dependable while new types are introduced.

**Independent Test**: Recreate each previously supported Integer, Float, String, List, and Sequence type and compare its identity, description, level, predefined forms, and compatibility results with the established Phase 1 behavior.

**Acceptance Scenarios**:

1. **Given** a previously supported primitive or composite type definition, **When** it is created and inspected after the expansion, **Then** its type identity, existing properties, description, and type level remain unchanged.
2. **Given** any previously supported provided and required type pair, **When** compatibility is checked, **Then** the result is unchanged from the established Phase 1 rules.
3. **Given** a consumer using an existing type's public creation and inspection entry points, **When** the expanded type system is used, **Then** those entry points remain available and their existing behavior is preserved.

### User Story 2 - Describe and Compare New Primitive Types (Priority: P1)

A data model author needs to express boolean, decimal, date, time, date-time, and duration values with their relevant constraints so consumers can verify whether provided values satisfy requirements.

**Why this priority**: These primitive types cover common value kinds that the existing system cannot yet describe.

**Independent Test**: Create constrained and unconstrained instances of each new primitive type, inspect its properties and level, and compare representative compatible and incompatible pairs.

**Acceptance Scenarios**:

1. **Given** a Boolean or Date type, **When** it is created and compared with the same type, **Then** it is always compatible with that type, reports Access, and identifies its values as comparable.
2. **Given** a Decimal with precision but no scale, **When** it is created, **Then** its scale is zero; when precision and scale are both specified, its integer-digit count equals precision minus scale.
3. **Given** a Decimal with zero or greater-than-65 precision, scale greater than precision, or scale without precision, **When** it is created, **Then** creation is rejected with the diagnostic specified for that invalid definition.
4. **Given** a required Decimal with a precision, **When** a provided Decimal has both precision and scale no greater than the required values, **Then** it is compatible; if the provided Decimal omits required precision, it is incompatible.
5. **Given** a Time or DateTime with a required time mode, **When** a provided value has the same mode, **Then** it is compatible; a missing or different provided mode is incompatible.
6. **Given** a Duration with a unit group and optional resolution, **When** it is created or compared, **Then** invalid group-resolution pairs are rejected and compatibility follows the required group's and resolution's constraints.

### User Story 3 - Describe and Compare New Composite Types (Priority: P1)

A data model author needs to describe sets and maps, including their element or key/value types and ordering, so that constraints on unique values and keys can be checked.

**Why this priority**: Set and map are common collection shapes and are also required members of the expanded collection categories.

**Independent Test**: Create ordered and unordered sets and maps with partial and complete constraints, then verify descriptions, levels, comparability, validation, and compatibility.

**Acceptance Scenarios**:

1. **Given** a Set with element type and ordering constraints, **When** it is compared with a required Set, **Then** each constraint specified by the required type must be present and compatible in the provided type.
2. **Given** a Map with key type, value type, and key ordering constraints, **When** it is compared with a required Map, **Then** each constraint specified by the required type must be present and compatible in the provided type.
3. **Given** an ordered Set with a specified non-comparable element type or an ordered Map with a specified non-comparable key type, **When** the type is created, **Then** creation is rejected with the applicable diagnostic.
4. **Given** a Set with ordered comparable elements or a Map with comparable key and value types, **When** its comparability is queried, **Then** the result follows the rules for all specified properties.
5. **Given** a request for a predefined Set or Map form, **When** it is obtained, **Then** the unconstrained, ordered, or unordered form has exactly the properties defined for that form.

### User Story 4 - Inspect Types and Their Categories (Priority: P2)

A consumer needs to retrieve the concrete type represented by a type object, identify types consistently, and know whether values of a type can be compared.

**Why this priority**: Type inspection and category membership let consumers make informed decisions without relying on type-specific construction details.

**Independent Test**: Request matching and mismatching concrete types from type objects, inspect every supported type identifier, and verify comparability for each concrete type and category.

**Acceptance Scenarios**:

1. **Given** a type object containing a requested concrete type, **When** the consumer requests that type, **Then** the concrete type content is returned.
2. **Given** a type object whose identifier differs from the requested concrete type, **When** the consumer requests that type, **Then** an exception identifies both the actual and requested type names.
3. **Given** any supported type identifier, **When** its stable name is requested, **Then** it returns the exact name associated with that identifier.
4. **Given** a Numeric, Collection, or Sequenceable category, **When** its members are inspected, **Then** the category includes the primitive and composite types specified for that category.
5. **Given** a constrained Collection or Sequenceable category, **When** a provided List, Sequence, Set, or Map is checked, **Then** its element type or Map value type must satisfy the category's constraint.
6. **Given** values of a supported type or category, **When** comparability is queried, **Then** the result matches the defined comparability rules for that type or category.

### Edge Cases

- Decimal precision is at its minimum, maximum, or beyond the maximum; scale is zero, equals precision, or exceeds precision.
- Decimal precision is omitted, or scale is provided without precision.
- Time or DateTime mode is omitted, matches the requirement, or conflicts with it.
- Duration resolution is omitted, is supplied without a group, or belongs to the other duration group.
- Duration resolution is equal to, coarser than, or finer than the required resolution.
- A Set or Map is ordered without a comparable element or key type; its element or key type is unspecified.
- A required Set or Map specifies only some of its optional constraints.
- A type object is asked to provide a concrete type with a different identifier.
- An existing Phase 1 type is compared with another type after identifiers and categories are expanded.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The system MUST preserve the observable identity, existing properties, descriptions, type levels, predefined forms, public creation and inspection entry points, and compatibility behavior of the previously supported Integer, Float, String, List, and Sequence types, except where category membership is expressly expanded by this feature.
- **FR-002**: The system MUST expose stable type identifiers and names in this order: Boolean, Integer, Float, Decimal, String, Date, Time, DateTime, Duration, List, Set, Map, Sequence, Numeric, Collection, and Sequenceable. The name for each identifier MUST be its exact listed label. Identifier numeric values MAY change from Phase 1; identifier identity is defined by the stable name, not a preserved numeric value.
- **FR-003**: A type object MUST allow a consumer to request its contained concrete data type or data type category by type. A matching request MUST return the corresponding content. A nonmatching request MUST throw an exception whose message identifies both names in the form “Type object's type is [actual], not [requested].”
- **FR-004**: The system MUST report whether values of each concrete type or category are comparable. Integer, Float, Decimal, String, Boolean, Date, Time, DateTime, and Duration values MUST be comparable; Sequence values MUST NOT be comparable; List values MUST be comparable.
- **FR-005**: Numeric MUST be comparable. Collection MUST be comparable only when it has a specified element type whose values are comparable. Sequenceable MUST NOT be comparable.
- **FR-006**: The system MUST provide a Boolean type representing true or false. Boolean MUST be compatible with Boolean, have Access level, and expose an unconstrained predefined type object.
- **FR-007**: The system MUST provide a Decimal type with optional precision and scale, and an optional integer-digit count derived as precision minus scale when both precision and scale are defined. Precision MUST be a positive whole number no greater than 65; scale MUST be a nonnegative whole number. Specifying precision without scale MUST set scale to zero. Invalid definitions MUST be rejected with these diagnostics: “A decimal's precision has to be greater than or equal to 1”; “Must specify a precision when specifying a scale.”; “The scale %1 is greater than the precision %2.”; and “The precision %1 is greater than the maximum precision of 65.” Decimal level MUST be Access when precision and scale are both defined, and Compare otherwise. The system MUST expose an unconstrained predefined Decimal type object.
- **FR-008**: A provided Decimal MUST satisfy a required Decimal when the required type has no precision, or when both types specify precision and scale and the provided precision and scale are each no greater than the required values. A provided Decimal without precision MUST NOT satisfy a requirement that specifies precision.
- **FR-009**: The system MUST provide a Date type that is always compatible with Date, has Access level, exposes a predefined Date type object, and identifies Date values as comparable.
- **FR-010**: The system MUST provide Time and DateTime types with an optional Local or Zoned mode. A requirement without a mode MUST accept either provided mode; a mode-specific requirement MUST be satisfied only by a provided type with the same mode. Each type MUST have Access level when its mode is specified and Compare level otherwise, and MUST expose predefined unconstrained, Local, and Zoned forms. Their values MUST be comparable.
- **FR-011**: The system MUST provide a Duration type with optional year-to-month or day-to-second unit group and optional resolution. Resolution MUST NOT be accepted without a group. Year-to-month MUST reject day, hour, minute, second, millisecond, microsecond, and nanosecond resolutions; day-to-second MUST reject year and month resolutions. Rejections MUST use these diagnostics: “Duration resolution specified without a specified duration unit group.”; “Duration resolution %1 is not compatible with a year-to-month duration.”; and “Duration resolution %1 is not compatible with a day-to-second duration.”
- **FR-012**: A provided Duration MUST satisfy a required Duration with no unit group. Otherwise, the provided group MUST be present and match the required group. If the required type specifies a resolution, the provided resolution MUST also be specified and be equal to or finer than the required resolution within the same unit group, where resolutions order from coarsest to finest as year, month, day, hour, minute, second, millisecond, microsecond, nanosecond (e.g., a required second resolution accepts a provided millisecond resolution and rejects a provided minute resolution). Duration MUST have Access level when its group is specified and Compare level otherwise; its values MUST be comparable.
- **FR-013**: The system MUST expose predefined Duration forms for unconstrained durations, year-to-month durations, and day-to-second durations.
- **FR-014**: The system MUST provide a Set type with optional element type and Ordered or Unordered ordering. A required Set MUST accept any provided Set when no constraints are specified; otherwise each specified required element type and ordering MUST be present and satisfied by the provided type. An ordered Set with a specified non-comparable element type MUST be rejected with the diagnostic “An ordered set requires an element type that is comparable, but the specified element type %1 is not supported for comparison.”
- **FR-015**: A Set MUST have Access level only when element type and ordering are specified and its element type has Access level; otherwise it MUST have Compare level. A Set value MUST be comparable only when the Set is ordered, has a specified element type, and that type's values are comparable.
- **FR-016**: The system MUST expose predefined Set forms for unconstrained, ordered, and unordered sets.
- **FR-017**: The system MUST provide a Map type with optional key type, value type, and Ordered or Unordered key ordering. A required Map MUST accept any provided Map when no constraints are specified; otherwise each specified required key type, value type, and key ordering MUST be present and satisfied by the provided type. An ordered Map with a specified non-comparable key type MUST be rejected with the diagnostic “An ordered map requires a key type that is comparable, but the specified key type %1 is not supported for comparison.”
- **FR-018**: A Map MUST have Access level only when key type, value type, and key ordering are specified and both types have Access level; otherwise it MUST have Compare level. A Map value MUST be comparable only when key and value types are specified and both types' values are comparable.
- **FR-019**: The system MUST expose predefined Map forms for unconstrained, ordered, and unordered maps.
- **FR-020**: Numeric MUST include Integer, Float, and Decimal. Collection MUST include List, Set, and Map. Sequenceable MUST include List, Sequence, Set, and Map.
- **FR-021**: The existing optional element constraint on Collection and Sequenceable MUST continue to be checked against each included type. It MUST compare with the element type for List, Sequence, and Set, and with the value type for Map; an included type without the applicable type MUST NOT satisfy a constrained category.
- **FR-022**: Each predefined form required by this feature MUST be available for consumers to use without manually recreating its properties.
- **FR-023**: The system MUST preserve the established behavior of all previously supported categories, including their Compare level and element constraints, except for the explicitly expanded membership and comparability rules defined in this feature.

### Key Entities *(include if data involved)*

- **Type**: An immutable description of a concrete data type or category, identified by a stable type identifier and exposing its properties, level, compatibility, and comparability.
- **Type Identifier**: The stable identity and name for each primitive type, composite type, or category.
- **Primitive Type**: A value type with optional kind-specific constraints, including the existing primitive types and Boolean, Decimal, Date, Time, DateTime, and Duration.
- **Composite Type**: A type that describes a grouping or producer of values, including the existing List and Sequence types and the new Set and Map types.
- **Type Category**: A named grouping of compatible types, including Numeric, Collection, and Sequenceable with their defined members and constraints.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: All 16 supported type identifiers return their exact required stable names.
- **SC-002**: 100% of previously supported primitive and composite regression cases retain their established identity, descriptions, levels, predefined forms, and compatibility results.
- **SC-003**: 100% of valid and invalid Decimal, Time, DateTime, Duration, Set, and Map cases in the requirements produce the specified properties, levels, compatibility decisions, or rejection diagnostics.
- **SC-004**: Comparability results for every supported concrete type and category match the rules in FR-004 and FR-005.
- **SC-005**: Every category's membership matches its defined member set, including all newly added types.
- **SC-006**: Consumers can retrieve matching concrete type content and receive an error naming both types for every mismatched type request.

## Assumptions

- The existing Phase 1 implementation and specifications define the baseline behavior for existing types; the additional requirements in [Phase2Specify.md](../../SDDInput/Phase2Specify.md) define the new behavior and intentional category expansions.
- Compatibility with previously generated types means preserving their observable identities, descriptions, levels, predefined forms, and compatibility decisions. Identifier numeric values are not part of the preserved identity and may be renumbered; binary ABI compatibility is not required.
- Duration resolution compatibility is directional: a provided resolution equal to or finer than the required resolution satisfies the requirement, within the applicable unit group.
- When a category element constraint is applied to a Map, it constrains the Map's value type; keys remain governed by the Map's own key-type constraints.
- Type definitions and category membership are immutable after a type object is created, consistent with the existing implementation.
