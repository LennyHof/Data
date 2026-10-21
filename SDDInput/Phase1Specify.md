# Data Library
The Data Library (Windows DLL or Linux SO) provides an API that adds a dynamic type system to statically typed languages like C++ or Rust, but it's not limited to those two languages. 

This dynamic type system has two sides, type and value, and this first phase focuses on establishing the basics of the type side. Later phases will complete the type side and add the value side.

# Type System Purpose
- To provide a runtime specification for both primitive and composite types, collectively known as data types, and their categories. 
- Support capture and comparison of required and provided types. An input, such as an operator operand, can define a required type, and a potential input specifies its provided type. In this use case, users need to know whether the provided type is compatible with the input.
- To provide loosely specified data types for comparison only, or data types that are specific enough for a data provider to provide a variable that can capture values of that data type.

# Type
A type contains either a data type or a data type category, not both.

Type has two compatibility checks:
- A method is-compatible-with that takes a required type and returns a boolean indicating if this type is compatible with the required type.
- A method check-compatible-with takes a required type and returns an error or exception with descriptive text showing that this type (name and properties) is not compatible with the required type (name and properties).

A provided type is considered compatible with a required type as follows:
- If the required type has a data type category, the required data type category checks whether the provided type is compatible with it.
- If the required type has a data type and the provided type has a data type category, they are incompatible.
- If both the required type and the provided type have data types, then the provided data type returns whether it is compatible with the required data type.

## Type Level
A type has a Type Level, which is one of:
- Compare: Types containing a data type category or a partially defined data type can only be used for recording required or provided types and their compatibility.
- Access: Types with a sufficiently defined data type can be used in schemas, to initialize variables, and to support comparison (i.e., Access implies Compare as well).

## Type ID

A type ID is a value from the TypeId enumeration, which includes labels for all available data type categories and data types. A type has a read-only method that provides access to the type’s ID, which you can use to safely access a type as a specific concrete data type category or data type. 

The initial TypeId enumeration labels corresponding to all initial data types and data type categories are:
- Integer
- Float
- String
- List
- Sequence
- Numeric
- Collection
- Sequenceable

The ordering of labels is concrete primitive types, then concrete composite types, then concrete data type categories.

# Data Type

A data type is a superclass of primitive and composite types.

# Primitive Type

A primitive type is a fundamental building block of a data model. It represents a value that the model treats as atomic, meaning it has no accessible constituent elements.

The key distinction is that the data model, not the physical representation, determines whether a type is primitive. For example, a string consists of characters, but the Data Library does not include a character primitive type; thus, a string is considered a primitive type.

## Is Compatible

Primitives of different types are always incompatible, while identical primitive types are compatible only if their optional properties are compatible, as determined by the specific primitive type.

## Type Level

Each primitive type reports its type level according to the level at which its optional properties exist.

# Initial Primitive Types

The data library will initially support the following primitive types:

## Integer Type

An integer type represents a whole number with two optional properties: integer encoding and integer storage.
- Integer Encoding: one of signed or unsigned.
- Integer Storage: one of 8-bit, 16-bit, 32-bit, or 64-bit.

A provided integer type is considered compatible with a required integer type as follows:
- If the required integer type specifies neither encoding nor storage, they are compatible.
- If the required integer type specifies encoding but the provided integer type does not, they are incompatible.
- If the required integer type specifies storage but the provided integer type does not, they are incompatible.
- If both the required and provided integer types specify encoding, they are compatible only if the encodings match.
- If both the required and provided integer types specify storage, they are compatible if the required integer’s storage is at least as large as the provided integer’s storage.

An integer type’s type level is Access if both its encoding and storage are provided, Compare otherwise.

## Float Type

A float type represents an approximate real number and has one optional property: float storage.
- Float Storage: one of 32-bit, or 64-bit.

A provided float type is considered compatible with a required float type as follows:
- If the required float type does not specify storage, they are compatible.
- If the required float type specifies storage but the provided float type does not, they are incompatible.
- If both the required and provided float types specify storage, they are compatible if the required float type’s storage is at least as large as the provided float type’s storage.

A float type’s type level is Access if its storage is provided, Compare otherwise.

## String Type

A string type represents a sequence of characters with optional properties: string encoding and string storage.
- String Encoding: one of Byte or Utf8.
- String Storage: one of Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size.
 
**Fixed Size**: The string has a specified fixed size.
- The string builder reports an error or throws an exception if you specify a fixed size for a UTF-8 string, with the message: Fixed-sized storage is unavailable for UTF-8 strings.

**Fixed Capacity**: The string has a specified fixed capacity, and its size can grow up to, but not beyond, that capacity.

**Initial Capacity**: The string has a specified initial capacity, which can grow if needed.

**Variable Size**: The string’s size and capacity start at zero and grow as needed.

A provided string type is considered compatible with a required string type as follows:
- If the required string type specifies neither encoding nor storage, they are compatible.
- If the required string type specifies encoding but the provided string type does not, they are incompatible.
- If the required string type specifies storage but the provided string type does not, they are incompatible.
- If both the required and provided string types specify encoding, they are compatible only if the encodings match.
- If both the required and provided string types specify storage, they are compatible only if the storage matches.

A string type’s type level is Access if both encoding and storage are provided, Compare otherwise.

# Composite Type

## Is Compatible

Composites of different types are always incompatible, while identical composite types are compatible only if their optional properties are compatible, as determined by the specific composite type.

## Type Level

Each composite type reports its type level according to the level at which its optional properties exist.

# Initial Composite Types

The data library will initially support the following composite types:

## List Type

A list type represents an ordered grouping of potentially non-unique values that are of a specific data type. Thus, a list can contain other lists or other collection types, as collection types are data types, creating a potentially deep composite structure.

A list type has two optional properties:
- Value type: the type of the list’s elements.
- List Storage: one of Fixed Size, Fixed Capacity, Initial Capacity, and Variable Size.

**Fixed Size**: The list has a specified fixed size.

**Fixed Capacity**: The list has a specified fixed capacity, and its size can grow up to, but not beyond, that capacity.

**Initial Capacity**: The list has a specified initial capacity and can grow if needed.

**Variable Size**: The list’s size and capacity start at zero and grow as needed.

The list type builder returns an error or throws an exception if you specify a list’s storage but not its value type. The error message should be: List storage is specified, but not value type.

A provided list type is considered compatible with a required list type as follows:
- If the required list type specifies neither value type nor storage, they are compatible.
- If the required list type specifies a value type but the provided list type does not, they are incompatible.
- If the required list type specifies storage but the provided list type does not, they are incompatible.
- If both the required and provided list types specify a value type, they are compatible only if the provided list type’s value type is compatible with the required list type’s value type.
- If both the required and provided list types specify storage, they are compatible only if the storage matches.

A list type’s type level is Access if both its value type and list storage are specified, and the value type’s type level is Access; otherwise, Compare.

## Sequence Type

A sequence type represents a sequence of values that are of a specific data type.

A sequence type has one optional property:
- Value type: the type of the sequence's elements.

A provided sequence type is considered compatible with a required sequence type as follows:
- If the required sequence type does not specify a value type, they are compatible.
- If the required sequence type specifies a value type but the provided sequence type does not, they are incompatible.
- If both the required and provided sequence types specify a value type, they are compatible only if the provided sequence type’s value type is compatible with the required sequence type’s value type.

A sequence type’s type level is Access if it has a value type and the value type’s type level is Access; otherwise, Compare.

# Data Type Category

A data type category represents a set of data types.

## Is Compatible

When at least one of a provided type and a required type contains a data type category, compatibility is determined as follows:
- A provided type containing a data type is compatible with a required type containing a data type category if the latter’s set of data types includes the provided data type. 
- A provided type containing a data type category is incompatible with a required type containing a data type.
- A provided type containing a data type category is compatible with a required type containing a data type category if all of the provided data type category’s set of data types are included in the required data type category's set of data types.
- When both the provided and required types contain the same concrete data type category, the provided concrete data type category evaluates compatibility based on the required one.

## Type Level

All data type categories have a Compare type level.

# Initial Data Type Categories

The data library will initially support the following data type categories:

## Numeric Type

A numeric type represents the set of primitive types that represent numbers.

Numeric’s data type set includes integer and float types.

## Collection Type

A collection type represents the set of composite types that collect values.

A collection’s data type set includes: 
- list type.

A collection type has one optional property:
- Value type: the type of the collection’s elements.

A provided collection type is considered compatible with a required collection type as follows:
- If the required collection type does not specify a value type, they are compatible.
- If the required collection type specifies a value type but the provided collection type does not, they are incompatible.
- If both the required and provided collection types specify a value type, they are compatible only if the provided collection type’s value type is compatible with the required collection type’s value type.

## Sequenceable Type

A Sequenceable type represents a category of composite types that are a sequence or from which a sequence can be obtained, such as a collection.

A sequenceable type data type set includes: 
- list type
- sequence types.

A sequenceable type has one optional property:
- Value type: the type of the collection’s elements.

A provided sequenceable type is considered compatible with a required sequenceable type as follows:
- If the required sequenceable type does not specify a value type, they are compatible.
- If the required sequenceable type specifies a value type but the provided sequenceable type does not, they are incompatible.
- If both the provided and required sequenceable types specify a value type, they are compatible only if the provided sequenceable type’s value type is compatible with the required sequenceable type’s value type.

# Type Builders

Builders build types, whether based on a concrete data type category, a concrete primitive type, or a concrete composite type. These builders follow the fluent builder pattern and provide methods to initialize all properties of the concrete class. The builder performs all error checking on provided property values; concrete type constructors do not, and after construction, those concrete types are read-only, providing only methods to read their properties. Builders return a reference-counted smart pointer to a type object initialized with an initialized concrete data type category, a concrete primitive type, or a concrete composite type. 