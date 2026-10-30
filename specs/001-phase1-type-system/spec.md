# Feature Specification: Phase 1 Data Type System

**Feature Branch**: `001-phase1-specification`

**Created**: 2026-10-20

**Status**: Draft

**Input**: User description: "Use the requirements listed in #Phase1Specify.md to generate the specification."
Source requirements: `SDDInput/Phase1Specify.md`.

## Clarifications

### Session 2026-10-29

- Q: How must Variable Size storage handle a numeric value? → A: Variable Size has no value; if the API allows a value to be specified, the system rejects it.

### Session 2026-10-20

- Q: Should fixed-size and capacity storage options include numeric values in a type description, and should compatibility require those values to match? → A: Include the numeric value and require the strategy and value to match.
- Q: What unit should string size and capacity values use for both Byte and Utf8 encodings? → A: Encoded bytes.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Describe Data Types (Priority: P1)

A library consumer describes supported primitive and composite data types, including properties
that define concrete types. The consumer can also describe partial types for comparison without
treating those partial descriptions as fully specified types.

**Why this priority**: Type descriptions are the basis for compatibility checks and later use in
schemas and variables.

**Independent Test**: Describe each supported primitive and composite type, check its identity and
type level, and confirm invalid property combinations are rejected.

**Acceptance Scenarios**:

1. **Given** an integer with signed encoding and 32-bit storage, **When** its description is
   created, **Then** its type level is Access.
2. **Given** an integer with encoding but no storage, **When** its description is created,
   **Then** its type level is Compare.
3. **Given** a UTF-8 string with fixed-size storage, **When** its description is created,
   **Then** creation reports "Fixed-sized storage is unavailable for UTF-8 strings."
4. **Given** a list with storage but no element type, **When** its description is created,
   **Then** creation reports "List storage is specified, but not value type."
5. **Given** a float with storage, a string with encoding and storage, a list with storage and an
   Access-level element type, and a sequence with an Access-level element type, **When** their
   descriptions are created, **Then** each has the Access type level.
6. **Given** a completed type description, **When** its properties are read later, **Then** those
   properties have not changed.

---

### User Story 2 - Compare Required and Provided Types (Priority: P1)

A consumer records a type required by an input or operation and compares it with a candidate
provided type. The consumer can check compatibility or request an explanation of an incompatibility.

**Why this priority**: Consumers need to know whether a provided type can satisfy an input's
requirements.

**Independent Test**: Compare pairs of types with matching and mismatching kinds and properties,
then check the compatibility result and the explanation for each incompatible pair.

**Acceptance Scenarios**:

1. **Given** a provided 32-bit signed integer and a required 64-bit signed integer, **When**
   compatibility is checked, **Then** the types are compatible.
2. **Given** a provided unsigned integer and a required signed integer, **When** compatibility is
   checked, **Then** the types are incompatible.
3. **Given** a provided 32-bit float and a required 64-bit float, **When** compatibility is
   checked, **Then** the types are compatible.
4. **Given** a provided float without storage and a required float with storage, **When**
   compatibility is checked, **Then** the types are incompatible.
5. **Given** provided and required strings with matching specified encoding and storage strategy
   and value, **When** compatibility is checked, **Then** they are compatible; a difference in a
   required property makes them incompatible.
6. **Given** provided and required lists with compatible element types and matching specified
   storage strategy and value, **When** compatibility is checked, **Then** the lists are
   compatible.
7. **Given** incompatible types, **When** the consumer requests an explanation, **Then** it names
   the provided and required types and the relevant properties that caused incompatibility.

---

### User Story 3 - Compare Types by Category (Priority: P2)

A consumer uses a broad category, such as numeric or collection, when a requirement does not name
one concrete type. The consumer can compare a provided concrete type or category against a required
category.

**Why this priority**: Categories let consumers express broad requirements while still checking
whether a provided type belongs to the required set.

**Independent Test**: Compare the supported concrete types and categories against each category's
membership and its optional element-type requirement.

**Acceptance Scenarios**:

1. **Given** a provided integer and a required numeric category, **When** compatibility is checked,
   **Then** they are compatible.
2. **Given** a provided collection category and a required concrete list type, **When**
   compatibility is checked, **Then** they are incompatible.
3. **Given** a provided collection category and a required sequenceable category, **When**
   compatibility is checked, **Then** they are compatible because every collection type belongs
   to the sequenceable category.
4. **Given** a provided sequenceable category and a required collection category, **When**
   compatibility is checked, **Then** they are incompatible because sequenceable includes types
   that collection does not.
5. **Given** provided and required collection categories with specified element types, **When**
   compatibility is checked, **Then** the provided element type is checked against the required
   element type.
6. **Given** any supported category, **When** its type level is checked, **Then** it is Compare.

### Edge Cases

- A required type omits an optional property: the provided property's value does not restrict
  compatibility for that property.
- A required type specifies a property that the provided type omits: the types are incompatible.
- Required integer or float storage is smaller than provided storage: the types are incompatible.
- String encodings, storage strategies, or specified size and capacity values differ: the types
  are incompatible.
- Variable Size storage has no numeric value. If the system allows one to be specified, the
  description is invalid.
- A provided list or sequence contains nested types: element compatibility is evaluated using the
  nested types' own rules.
- Different primitive kinds or different composite kinds are compared: they are incompatible.
- A category is provided where a concrete data type is required: they are incompatible.
- The provided category includes a type that is not in the required category: the categories are
  incompatible.
- A type has a data type and a category at the same time: the description is invalid.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The system MUST represent a type as either a data type or a data type category, but
  not both.
- **FR-002**: The system MUST support integer, float, string, list, and sequence data types, and
  numeric, collection, and sequenceable categories.
- **FR-003**: Each type MUST report a unique type identity that distinguishes every supported data
  type and category. Initial identities MUST be ordered as Integer, Float, String, List, Sequence,
  Numeric, Collection, and Sequenceable.
- **FR-004**: Each type MUST report its read-only properties and Type Level. Compare-level types
  MUST support recording required or provided types and compatibility checks. Access-level types
  MUST support those same operations and MUST also be eligible for use in schemas and variable
  initialization. This eligibility is a type-level capability; implementing schemas, variables, or
  variable initialization is outside the scope of Phase 1.
- **FR-005**: A primitive type MUST be atomic in the data model, regardless of its physical
  representation. Different primitive kinds MUST be incompatible.
- **FR-006**: Integer types MUST support signed or unsigned encoding and 8-bit, 16-bit, 32-bit, or
  64-bit storage. An integer MUST be Access only when both encoding and storage are specified;
  otherwise, it MUST be Compare.
- **FR-007**: Integer compatibility MUST be true when the required integer specifies neither
  encoding nor storage. A required encoding MUST be present and match in the provided integer.
  Required storage MUST be present in the provided integer, and the required storage MUST be at
  least as large as the provided storage.
- **FR-008**: Float types MUST support 32-bit or 64-bit storage. A float MUST be
  Access when storage is specified and Compare otherwise.
- **FR-009**: Float compatibility MUST be true when the required float omits storage. When the
  required float specifies storage, the provided float MUST specify storage and the required
  storage MUST be at least as large as the provided storage.
- **FR-010**: String types MUST support Byte and Utf8 encodings, and Fixed Size, Fixed Capacity,
  Initial Capacity, and Variable Size storage. Fixed Size, Fixed Capacity, and Initial Capacity
  MUST include a numeric value in encoded bytes. Variable Size MUST have no numeric value; if the
  system allows one to be specified, it MUST reject the description. A string MUST be Access only
  when encoding and storage are both specified.
- **FR-011**: String compatibility MUST be true when the required string omits both encoding and
  storage. Each property specified by the required string MUST be present in the provided string
  and match it exactly, including the numeric value for Fixed Size, Fixed Capacity, or Initial
  Capacity storage.
- **FR-012**: A UTF-8 string MUST NOT use Fixed Size storage. The system MUST report
  "Fixed-sized storage is unavailable for UTF-8 strings." when this combination is requested.
- **FR-013**: List types MUST represent ordered groups of values that can include duplicates.
  A list MUST support an optional element type and Fixed Size, Fixed Capacity, Initial Capacity,
  or Variable Size storage. Fixed Size, Fixed Capacity, and Initial Capacity MUST include a
  numeric value. Variable Size MUST have no numeric value; if the system allows one to be
  specified, it MUST reject the description.
- **FR-014**: A list MUST specify an element type when it specifies storage. Otherwise, the system
  MUST report "List storage is specified, but not value type."
- **FR-015**: Different composite kinds MUST be incompatible. List compatibility MUST require
  every property specified by the required list to be present in the provided list. Specified
  element types MUST be compatible recursively, and specified storage strategies and numeric
  values MUST match.
- **FR-016**: A list MUST be Access when it specifies storage and an Access-level element type.
  Otherwise, it MUST be Compare.
- **FR-017**: Sequence types MUST support an optional element type. A sequence MUST be Access when
  it has an Access-level element type and Compare otherwise.
- **FR-018**: Sequence compatibility MUST be true when the required sequence omits its element
  type. When the required sequence specifies an element type, the provided sequence MUST specify
  one, and the provided element type MUST be compatible with the required element type.
- **FR-019**: The numeric category MUST include integer and float types. The collection category
  MUST include list types. The sequenceable category MUST include list and sequence types.
  All categories MUST be Compare.
- **FR-020**: A concrete provided type MUST be compatible with a required category when the
  category includes that type. A provided category MUST be incompatible with a required concrete
  type. A provided category MUST be compatible with a required category when every type in the
  provided category belongs to the required category.
- **FR-021**: When the provided and required types contain the same category, the provided
  category MUST apply its category-specific compatibility rules. Collection and sequenceable
  categories MUST support an optional element type. When both categories specify an element type,
  the provided element type MUST be compatible with the required element type.
- **FR-022**: The system MUST provide a compatibility check that returns a boolean result and a
  check that reports incompatibility with the names and relevant properties of both types.
- **FR-023**: Type properties MUST be validated before a type description is created. A created
  type description MUST be read-only.

### Non-Functional Requirements

- **NFR-001**: Compatibility checks MUST terminate for any finite nested type descriptions.

### Key Entities *(include if feature involves data)*

- **Type**: A description of either a data type or a category. It has a unique identity,
  properties, a Type Level, and compatibility behavior.
- **Primitive Type**: An atomic data type. Phase one includes integer, float, and string.
- **Composite Type**: A data type that groups or sequences other types. Phase one includes list
  and sequence.
- **Data Type Category**: A set of data types used to express broad compatibility requirements.
  Phase one includes numeric, collection, and sequenceable.
- **Type Property**: An optional characteristic, such as encoding, storage, or element type, that
  affects Type Level or compatibility.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: Consumers can describe all 5 supported data types and all 3 supported categories.
- **SC-002**: A conformance review verifies the expected result for every compatibility rule in
  this specification.
- **SC-003**: Every invalid property combination named in this specification is rejected. The
  string and list validation failures report their specified exact messages.
- **SC-004**: Consumers can distinguish Access from Compare for every supported type and category.
- **SC-005**: Every incompatibility explanation names the provided and required types and identifies
  the property or category rule that caused the incompatibility.
- **SC-006**: A completed type description does not change after creation.

## Assumptions

- Phase one specifies type descriptions and compatibility behavior. It does not provide runtime
  values; later phases add values and complete variable use.
- Storage strategies are part of type descriptions. Allocation, value growth, and the runtime
  behavior of fixed storage are outside this phase.
- Fixed-size and capacity strategies include a numeric value in the type description. Compatibility
  requires the same strategy and value.
- String size and capacity values use encoded bytes for both Byte and Utf8 strings.
- “Provided” means the candidate type being checked. “Required” means the type or category whose
  compatibility rules are applied to the candidate.
- Compatibility uses the storage ordering stated in the source requirements: required integer or
  float storage must be equal to or larger than provided storage.
- A property omitted by the required type places no constraint on that property. A required
  property omitted by the provided type makes the types incompatible.
- The source requirements define integer and float storage widths and string/list storage
  strategies, but do not specify performance or concurrent-use targets.
