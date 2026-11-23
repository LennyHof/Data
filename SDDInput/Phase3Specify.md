# Purpose

To improve the Data library’s type system in preparation for including values of concrete access-level data types in later phases. 

# Type Inheritance 

Currently, Type includes, via smart pointers, either a Data Type Category or a Data Type. This has been found not to fit how value accessors will consume concrete data types. 

The change is to have Data Type Category and Data Type inherit from Type instead. This eliminates the need for Type’s current use of two smart pointers and enables downcasting a smart pointer to Type to a smart pointer to a specific derived Data Type Category or Data Type.

# Descriptor Cache

Now with both Data Type Category and Data Type inheriting from Type, they don’t each need their own descriptor cache; a single one owned by Type is sufficient.

# Factory Functions

Currently, all factory functions for concrete Data Types and Data Type Categories return a smart pointer to Type, but now that Data Type Categories and Data Type inherit from Type, this is no longer necessary, and it is more usable if they return a smart pointer to the concrete type.

# As

Type’s “as” method, introduced in phase 2, needs to be updated to return a shared pointer to a const concrete type instead of a concrete reference, as it currently does. 

# Accessor ID

An accessor ID is a value from the AccessorID enumeration. 

This feature adds an optional accessor ID to the Type base class, which concrete Data Types calculate and initialize at construction time based on access level and potentially its properties. This guides users to the correct accessor/adaptor pair (defined in a later phase) to use for a given data type. 

The following maps access level data types, possibly with specific property values, to accessor IDs.

| Type     | Property Value              | Accessor ID         |
|----------|-----------------------------|---------------------|
| Boolean  !                             ! Boolean             |
| Integer  |                             | Integer             |
| Float    |                             | Float               |
| Decimal  |                             | Decimal             |
| Strng    | encoding==Byte              | ByteString          |
| String   | encoding==Utf8              | Utf8String          |
| Date     |                             | Date                |
| Time     |                             | Time                |
| DateTime |                             | DateTime            |
| Duration | unit group == year-to-month | YearToMonthDuration |
| Duration | unit group == day-to-second | DayToSecondDuration |
| List     |                             | List                |
| Set      |                             | Set                 |
| Map      |                             | Map                 |
| Sequence |                             | Sequence            |

