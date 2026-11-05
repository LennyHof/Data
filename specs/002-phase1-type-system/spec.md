# Feature Specification: Phase 1 Type System

**Feature Branch**: `[003-phase1-type-system]`

**Created**: 2026-11-04

**Status**: Draft

**Input**: User description: "Use the requirements listed in SDDInput/Phase1Specify.md to generate the specification."

## Clarifications

### Session 2026-11-04

- Q: When comparing two String or List types that use the same storage mode but have different size or capacity values, should they be compatible? → A: Require the same storage mode and the same numeric size/capacity value, if applicable.
- Q: When a required Collection or Sequenceable category specifies an element-type constraint, which provided types must satisfy that constraint? → A: Every provided type the required category includes (concrete data type or category); a provided type without an element type is incompatible.
- Q: When a detailed compatibility check fails, should it report only the first incompatibility found or all incompatibilities? → A: Report the first incompatibility found, including the provided/required types and properties at the failing (possibly nested) position.

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Describe Supported Types (Priority: P1)

A data model author needs to describe primitive values, composite values, or a category of values so that inputs and data providers can agree on the shape of data they accept or provide.

**Why this priority**: Defining the supported types is the foundation for recording and comparing requirements and provided values.

**Independent Test**: Define each initial primitive, composite, and category type, inspect its identifying information and properties, and confirm the type reports the expected level.

**Acceptance Scenarios**:

1. **Given** a request to describe an initial type, **When** the user selects Integer, Float, String, List, Sequence, Numeric, Collection, or Sequenceable, **Then** the resulting type identifies exactly that data type or category.
2. **Given** an integer type with signed encoding and 32-bit storage, **When** the user inspects its description and level, **Then** the description identifies both properties and the type reports Access.
3. **Given** an integer type with no defined properties, **When** the user inspects its description and level, **Then** undefined properties are shown as `None` and the type reports Compare.
4. **Given** a type contains a data type category, **When** the user inspects its level, **Then** it reports Compare.
5. **Given** a Float with storage and a String with encoding and storage, **When** their levels are checked, **Then** both report Access.
6. **Given** a request for a prebuilt initial type, **When** the user selects one of the specified primitive, composite, or category defaults, **Then** its properties match the predefined form for that type.

### User Story 2 - Compare Provided and Required Types (Priority: P1)

A consumer needs to determine whether a possible input satisfies a required type, including requirements on primitive properties, nested element types, storage, and categories.

**Why this priority**: Type compatibility is the central decision the type system must support.

**Independent Test**: Exercise compatible and incompatible provided/required type pairs and verify both the yes/no result and descriptive failure details.

**Acceptance Scenarios**:

1. **Given** a required type with no property constraints, **When** a provided type of the same kind has additional properties, **Then** the types are compatible.
2. **Given** a required type specifies a property, **When** the provided type omits that property or specifies an incompatible value, **Then** the types are incompatible.
3. **Given** a provided integer has the same encoding as a required integer and storage no larger than the required storage, **When** compatibility is checked, **Then** the types are compatible.
4. **Given** a provided list or sequence has an element type, **When** it is compared with a required type of the same kind, **Then** compatibility depends on whether the provided element type satisfies the required element type.
5. **Given** a provided concrete data type and a required category that includes it, **When** compatibility is checked, **Then** the types are compatible; if the category excludes it, they are incompatible.
6. **Given** a provided category and a required category, **When** the required category includes every type in the provided category, **Then** the types are compatible.
7. **Given** a required Collection or Sequenceable category with an element constraint, **When** any provided type it includes (a concrete List or Sequence, or an included category) is checked, **Then** the provided type must specify an element type that satisfies the required element type, and a provided type without an element type is incompatible.
8. **Given** a compatibility check fails, **When** the user requests the detailed check, **Then** the result reports the first incompatibility found, identifying the provided and required types and their properties at the failing (possibly nested) position.
9. **Given** a UTF-8 string is assigned Fixed Size storage or a List is assigned storage without an element type, **When** the type is defined, **Then** the request fails with the diagnostic required for that invalid definition.

### User Story 3 - Use Fully Defined Types (Priority: P2)

A data model author needs to distinguish types that are sufficiently specified for use in schemas and variable initialization from types intended only for recording and comparison.

**Why this priority**: The distinction prevents incomplete type descriptions from being treated as usable value types while preserving their value for compatibility checks.

**Independent Test**: Define types with complete and incomplete property sets and verify their levels and permitted uses, including nested element types.

**Acceptance Scenarios**:

1. **Given** a type's required properties are fully defined, **When** the user checks its level and eligibility, **Then** it reports Access and may be used in schemas and to initialize variables.
2. **Given** a type is partially defined or contains a category, **When** the user checks its level and eligibility, **Then** it reports Compare and remains available for compatibility comparisons only.
3. **Given** a list has storage and an Access-level element type, **When** its level is checked, **Then** it reports Access.
4. **Given** a sequence's element type is Compare-level, **When** its level is checked, **Then** the sequence reports Compare.

### User Story 4 - Identify and Inspect Types (Priority: P2)

A consumer needs stable, concise type names and a complete description of type properties to identify types and understand compatibility results.

**Why this priority**: Stable identification and readable descriptions make type comparisons understandable and support reliable use by data providers and consumers.

**Independent Test**: Obtain each initial type's identifier and short name, inspect representative complete and partial descriptions, and verify names and property values are consistent.

**Acceptance Scenarios**:

1. **Given** any initial type identifier, **When** its short name is requested, **Then** the result is the corresponding stable name.
2. **Given** a type has specified and unspecified optional properties, **When** its full description is requested, **Then** all properties are represented and unspecified values appear as `None`.
3. **Given** a type is created, **When** a consumer later inspects it, **Then** its identity, properties, and level have not changed.

### Edge Cases

- A provided type omits a property required by the requested type.
- A property is defined on one side of a comparison but not the other.
- Integer storage is smaller than, equal to, or larger than the required storage.
- A fixed-size UTF-8 string is requested.
- List storage is specified without an element type.
- A storage mode that requires a numeric value is specified without one, Variable Size storage is specified with one, or a zero size or capacity is requested.
- Nested composite element types are compared recursively.
- List storage modes differ even when element types are compatible.
- A concrete type is compared with a category that does not contain it.
- A category is compared with a concrete required type.
- All supported categories are nonempty (FR-027), so comparisons never involve an empty category.
- A required category specifies an element type and the provided type (concrete or category) omits an element type.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The system MUST represent a type as either one data type or one data type category, together with a type identifier; a type MUST NOT contain both.
- **FR-002**: The system MUST provide the initial type identifiers Integer, Float, String, List, Sequence, Numeric, Collection, and Sequenceable, ordered as primitive types, composite types, then categories.
- **FR-003**: The system MUST provide a stable short name for each initial type identifier. The short names are `Integer`, `Float`, `String`, `List`, `Sequence`, `Numeric`, `Collection`, and `Sequenceable`.
- **FR-004**: A constructed type MUST remain immutable and expose only read-only information.
- **FR-005**: The system MUST describe a type and its properties in a complete representation, using `None` for each unspecified optional property. The description format MUST be `ShortName(property: value, …)`, with properties in the kind-defined order: Integer — encoding, storage; Float — storage; String — encoding, storage; List — element type, storage; Sequence — element type; Collection and Sequenceable — element type; Numeric has no properties and renders as its short name alone. A storage value renders as the mode name, followed by its numeric value in parentheses when one is defined (for example `Fixed Size(10)`). An element type renders as the nested type's full description. Example: `List(element type: Integer(encoding: Signed, storage: 32 bits), storage: Fixed Size(10))`.
- **FR-006**: The system MUST provide a compatibility result for a provided type against a required type and a detailed check that, on failure, reports the first incompatibility found. The failure report MUST contain the FR-005 descriptions of the provided and required types at the failing position and, when the failure occurs within an element type, a statement of the nested element position (for example, the element type of the outer List). The exact sentence wording of the report is left to the design. On success, the detailed check MUST report that the types are compatible with no diagnostic details.
- **FR-007**: When the required type is a category, compatibility MUST be determined by that category; a category used as the provided type MUST NOT satisfy a concrete required data type.
- **FR-008**: Primitive types of different kinds MUST be incompatible. Primitive types of the same kind MUST be compatible only when their defined properties satisfy the rules for that kind. In general, each property specified by a required type MUST be present in the provided type and satisfy that kind's property rule; a required type that specifies no property imposes no constraint.
- **FR-009**: The system MUST support Integer with optional signed or unsigned encoding and optional 8-, 16-, 32-, or 64-bit storage. A required integer with no specified constraints MUST accept any provided integer; each specified required property MUST be present in the provided type and compatible. Encodings MUST match, and provided storage MUST be no larger than required storage.
- **FR-010**: The system MUST support Float with optional 32- or 64-bit storage. A required float with no storage constraint MUST accept any provided float; when required storage is specified, the provided type MUST specify storage no larger than the required storage.
- **FR-011**: The system MUST support String with optional Byte or UTF-8 encoding and optional Fixed Size, Fixed Capacity, Initial Capacity, or Variable Size storage. Fixed Size MUST have a specified size. Fixed Capacity MUST allow growth up to, but not beyond, its specified capacity. Initial Capacity MUST begin at its specified capacity and allow further growth. Variable Size MUST begin with zero size and capacity, grow as needed, and have no associated numeric value. Required string properties MUST be present in the provided type and match the required values. When both types specify storage, the storage mode and any associated numeric size or capacity value MUST match.
- **FR-012**: The system MUST reject a request for Fixed Size storage on a UTF-8 string and report `Fixed-sized storage is unavailable for UTF-8 strings`.
- **FR-013**: The system MUST provide an unspecified Integer, signed and unsigned Integer types at 8, 16, 32, and 64 bits, an unspecified Float and 32- and 64-bit Float types, and an unspecified String plus Byte/Variable Size and UTF-8/Variable Size String types.
- **FR-014**: Composite types of different kinds MUST be incompatible, and a primitive type and a composite type MUST be incompatible in either direction. Composite types of the same kind MUST be compatible only when their defined properties satisfy that kind's rules.
- **FR-015**: The system MUST support List as an ordered grouping that may contain duplicate values, with optional element type and Fixed Size, Fixed Capacity, Initial Capacity, or Variable Size storage. Fixed Size MUST have a specified size. Fixed Capacity MUST allow growth up to, but not beyond, its specified capacity. Initial Capacity MUST begin at its specified capacity and allow further growth. Variable Size MUST begin with zero size and capacity, grow as needed, and have no associated numeric value.
- **FR-016**: A List MUST be compatible with a required List only when every required property is present and compatible; element types MUST be compared recursively, applying the same provided/required compatibility rules — including category rules — at each nesting level, and when both sides specify storage, the storage mode and any associated numeric size or capacity value MUST match.
- **FR-017**: The system MUST reject specified List storage without a specified element type and report `List storage is specified, but not element type`.
- **FR-018**: The system MUST provide an unspecified List type.
- **FR-019**: The system MUST support Sequence with an optional element type. A Sequence has no storage property; its values are produced in order rather than stored. A required Sequence without an element constraint MUST accept any Sequence; otherwise, the provided Sequence MUST specify an element type compatible with the required element type.
- **FR-020**: The system MUST provide an unspecified Sequence type.
- **FR-021**: The system MUST support the Compare and Access type levels. Types containing categories or incomplete data type properties MUST report Compare; Access MUST imply Compare and be limited to data types sufficiently specified for use in schemas and variable initialization, as defined per kind in FR-022 and FR-023.
- **FR-022**: Integer MUST report Access only when both encoding and storage are specified. Float MUST report Access only when storage is specified. String MUST report Access only when both encoding and storage are specified.
- **FR-023**: List MUST report Access only when storage and an Access-level element type are specified. Sequence MUST report Access only when it has an Access-level element type.
- **FR-024**: The system MUST support Numeric as the category containing Integer and Float, and provide its unspecified category type.
- **FR-025**: The system MUST support Collection as the category containing List, with an optional element type constraint, and provide its unconstrained category type. When a required Collection specifies an element type, every provided type it includes — a concrete List or an included category — MUST specify an element type compatible with the required element type; a provided type without an element type is incompatible.
- **FR-026**: The system MUST support Sequenceable as the category containing List and Sequence, with an optional element type constraint, and provide its unconstrained category type. When a required Sequenceable specifies an element type, every provided type it includes — a concrete List or Sequence, or an included category — MUST specify an element type compatible with the required element type; a provided type without an element type is incompatible.
- **FR-027**: Every supported category MUST represent at least one data type. A category is included in another category when every data type it represents is included in the other. When comparing categories, the provided category MUST be compatible with the required category only if all types in the provided category are included in the required category. A required category's category-specific compatibility rules (such as element-type constraints) MUST also be applied to every provided type the category includes, whether a concrete data type or another category.
- **FR-028**: Every category MUST report Compare.
- **FR-029**: A storage size or capacity value is a count and MUST be greater than zero; the system MUST reject a zero value and report `Storage size or capacity must be greater than zero`. The system MUST reject a String or List storage definition whose mode requires a numeric value when that value is not specified, and report `Fixed Size storage is specified, but not its size`, `Fixed Capacity storage is specified, but not its capacity`, or `Initial Capacity storage is specified, but not its capacity` for the respective mode. The system MUST reject a Variable Size storage definition that specifies a numeric value and report `Variable Size storage does not accept a size or capacity value`.
- **FR-030**: A rejected type definition MUST NOT produce a type; no partially constructed type is observable, and the rejection has no effect on existing types.

### Predefined Types

The predefined types required by FR-013, FR-018, FR-020, and FR-024–FR-026 are consolidated below (20 total). In this table, *unspecified* and *unconstrained* mean every optional property is left unset; such a type imposes no property constraint when used as a required type.

| # | Predefined Type | Properties | Source |
|---|-----------------|------------|--------|
| 1 | Integer | unspecified | FR-013 |
| 2–5 | Integer | signed; 8-, 16-, 32-, or 64-bit | FR-013 |
| 6–9 | Integer | unsigned; 8-, 16-, 32-, or 64-bit | FR-013 |
| 10 | Float | unspecified | FR-013 |
| 11–12 | Float | 32- or 64-bit | FR-013 |
| 13 | String | unspecified | FR-013 |
| 14 | String | Byte encoding; Variable Size storage | FR-013 |
| 15 | String | UTF-8 encoding; Variable Size storage | FR-013 |
| 16 | List | unspecified | FR-018 |
| 17 | Sequence | unspecified | FR-020 |
| 18 | Numeric | unspecified | FR-024 |
| 19 | Collection | unconstrained | FR-025 |
| 20 | Sequenceable | unconstrained | FR-026 |

### Key Entities

- **Type**: An immutable description containing exactly one data type or category, an identifier, and a type level.
- **Data Type**: A primitive or composite type whose values can be represented by the data model.
- **Primitive Type**: An atomic data type with kind-specific optional properties and compatibility rules.
- **Composite Type**: An ordered or sequence-based data type that can contain values of another type, potentially nested.
- **Data Type Category**: A nonempty set of data types used to describe broader requirements and compare against concrete types or other categories.
- **Type Identifier**: A stable label for one initial type or category, with a corresponding short name.
- **Type Level**: A classification of a type as Compare-only or Access-capable.
- **Type Property**: A kind-specific constraint, such as encoding, storage, or element type, that contributes to type level and compatibility.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: All eight initial type identifiers have a stable short name and appear in the required primitive, composite, and category order.
- **SC-002**: Users can represent all three initial primitive types, both initial composite types, and all three initial categories with the properties and predefined forms listed in the requirements.
- **SC-003**: All compatibility cases defined by FR-006–FR-011, FR-014–FR-016, FR-019, and FR-025–FR-027, exercised in User Story 2's acceptance scenarios, and listed under Edge Cases produce the specified compatible or incompatible result, including property constraints, recursive element types, category membership, and storage-size direction.
- **SC-004**: In a task-based evaluation with at least 10 participants and 10 representative type comparisons selected to cover the SC-003 case classes, at least 90% of participants state the correct compatible or incompatible verdict for each comparison using only the type descriptions and compatibility results.
- **SC-005**: In the same task-based evaluation, at least 90% of participants correctly classify 10 representative types as Compare-only or Access and identify the permitted uses of each level.

## Assumptions

- This feature covers only the type side of the Data Library; value representation and value operations are outside this phase. Storage-mode semantics (growth, initial size, and capacity behavior) are definitional only in this phase — they give storage properties their meaning for compatibility decisions, and their run-time behavior is deferred to the value phase.
- The initial supported types and category memberships are limited to those listed in the requirements.
- Optional property compatibility follows the specified type-specific rules; unspecified requirements impose no constraint.
- Invalid type definitions and failed detailed compatibility checks MUST be reported with the required diagnostic text and identifying details.
- Type descriptions use stable type names and the literal marker `None` for unspecified optional properties.
- Usability outcomes in Success Criteria are measured with representative users familiar with data modeling concepts and without requiring knowledge of internal implementation.
- No quantified performance, concurrency, or resource requirements are imposed in this phase; operations are expected to be in-memory and proportional to nesting depth, and immutable types MUST be safe to read concurrently.
