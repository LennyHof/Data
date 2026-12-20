# Purpose

To extend the Data library to include the concept of a value and enable learning about the data types that correspond to a subset of C++ types.

# Data Type For

Some accessors can be initialized with a value, such as the Int accessor constructor that takes an int64 value. We want to extend this convenience to Value objects as well. 

For this to work, we need a data_type_for generic function that returns a prebuilt data type for all data types whose concrete accessors have default values and can be constructed with a data type alone.

The initial data-type-for mappings are:

|     C++ Type     |   Data Type   |
|------------------|---------------|
| std::int8_t      | int8()        |
| std::int16_t     | int16()       |
| std::int32_t     | int32()       |
| std::int64_t     | int64()       |
| std::uint8_t     | uint8()       |
| std::uint16_t    | uint16()      |
| std::uint32_t    | uint32()      |
| std::uint64_t    | uint64()      | 
| std::float32_t   | float32()     |
| std::float64_t   | float64()     |

More mappings will be added in subsequent phases.

# Accessor Improvements

Add a constructor to Int and UInt accessors that takes an integer type, stores it, and initializes its embedded storage to zero. Report an error if the integer type is not Access level.

Add a constructor to the Float accessor that takes a float type, stores it, and initializes its embedded storage to zero. Report an error if the float type is not Access level. 

# Value

Value represents an instance of a data type, whether primitive or composite, by containing a single accessor instance by unique pointer whose concrete type depends on the accessor ID of the data type the value represents.

# Value Construction

## Default Constructor

Value has no default constructor, as it must contain an initialized concrete accessor, and which one cannot be determined by default.

## Copy Constructor

Value has a copy constructor that, based on the other’s accessor ID, creates the correct concrete accessor by copying the other’s accessor downcast to the correct concrete type.

For this phase, we have only three of these concrete accessors: Int, Uint, and Float. Later phases will introduce more accessors, and this constructor will have to be updated accordingly.

## Move Constructor

Value will have a move constructor that takes ownership of the other’s accessor.

## Constructor Taking an Accessor by Move

This Value constructor takes ownership of a previously constructed accessor that is not already wrapped in a Value object.

## Constructor Taking a Data Type

This generic constructor requires that the concrete accessor associated with the passed-in data type has a constructor that takes a data type alone.

## Constructor Taking a C++ Value

This generic constructor requires a data-type-for mapping for the C++ value’s type.

It determines the concrete accessor to create based on the accessor ID of the mapping result, then constructs it with the passed-in C++ value.

# Value Assignment

## Copy Assignment

This assignment first checks if this and the other Value have the same accessor ID values, and if not reports the error: “Value of data type {} cannot be assigned to a value of data type {}.” Substituting the other’s type name and this type’s name. When passing the check, it downcasts both this value’s accessor and the other value’s accessor to the common concrete accessor and invokes assignment between them.

## Move Assignment

Value will not support move assignment as that would break the invariant that a Value object always has an accessor.

# Accessing a Value Object’s Data Type

Value object users often need to learn the data type the value object is associated with by calling its data_type method, which in turn calls its accessor’s data_type method.

# Accessing a Value Object’s Concrete Accessor

Value object users often need to access its concrete accessor to work with values of its initialized type. 

This feature adds a method to the type class that casts the type object’s content to a provided concrete type:

An “as” generic method that takes a concrete accessor as its generic parameter, compares that generic parameter’s accessor ID to that of the object’s type, and, when matching, downcasts the stored data type to that of the generic parameter, and when not matching, throws an exception stating that the Value is a (the accessor ID name), not a (the generic parameter’s accessor ID name). For example: “Value is a List, not an Integer.”

# Value’s Initial Concrete Accessor Support

Ultimately, each accessor ID will have a concrete accessor, and Value will support all of them. In this pass, though, Value supports only the accessors built in previous passes.
- Int: corresponding to the Int accessor ID.
- UInt: corresponding to the UInt accessor ID.
- Float: corresponding to the Float accessor ID.

Accessors for the remaining accessor IDs will be added in subsequent phases as their concrete accessors are introduced.

