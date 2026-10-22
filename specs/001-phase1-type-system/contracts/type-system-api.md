# Type System API Contract

This contract describes the public behavior consumers may rely on. It does not prescribe concrete C++ names or declaration syntax; those are implementation-phase decisions.

## Description creation

- Create a type description for Integer, Float, String, List, Sequence, Numeric, Collection, or Sequenceable.
- Accept only properties valid for the selected identity.
- Return a read-only description on success.
- Reject invalid combinations before the description is observable. Preserve the exact specified error text for invalid UTF-8 fixed-size strings and lists with storage but no element type.
- Expose the unique type identity, read-only properties, and Type Level.

## Compatibility

Provide:

1. A compatibility operation that accepts `provided` and `required` descriptions and returns a boolean.
2. An explanatory operation over the same pair that identifies both descriptions and the rule/property responsible for incompatibility.

Both operations use identical compatibility semantics. Explanations must be deterministic for the same pair of inputs.

## Compatibility semantics

- Required properties constrain the provided description; omitted required properties do not.
- Required integer/float storage is compatible when its width is greater than or equal to the provided width.
- Required string/list storage strategy and associated numeric value must match exactly.
- Nested element types are compared recursively.
- Category membership and category-subset behavior follow the rules in `data-model.md`.

## Type Level

Return Access or Compare according to the concrete-type rules in `data-model.md`; all category descriptions are Compare. This phase does not implement runtime values, schemas, allocation, or variable initialization.
