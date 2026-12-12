# Purpose

To extend the Data library to include accessors for an initial subset of existing types built in phases one and two. A subsequent phase will add accessors for the remaining existing types. 

# Accessor ID Update

In phase 3, the integer type maps to the Integer accessor ID, whether signed or unsigned. The update maps unsigned integers to a new UInt accessor ID, while signed integers map to the existing Integer ID renamed to Int. 

This means adding a UInt value to the AccessorID enumeration directly following the Int value.

For access-level types, the integer type now sets its accessor ID to Int when signed and UInt when not. 

In phase 3, the time type maps to the Time accessor ID, whether zoned or not. The update maps zoned time types to a new ZonedTime accessor ID, while unzoned time types continue to map to the Time accessor ID.

This means adding a ZonedTime value to the AccessorID enumeration directly following the Time value.

In phase 3, the date-time type maps to the DateTime accessor ID, whether zoned or not. The update maps zoned date-time types to a new ZonedDateTime accessor ID, while unzoned date-time types continue to map to the DateTime accessor ID.

This means adding a ZonedDateTime value to the AccessorID enumeration directly following the DateTime value.

# Accessors

For access-level data types, concrete accessors provide the public interface for their values, allowing you to update and examine them.

For example, a float accessor lets you set and access a float value.

There are two ways that a concrete accessor works with the underlying value:
- Via an adaptor, which it points to via a unique pointer.
- Via 64-bit embedded storage.

These two ways are mutually exclusive, and both take up 64 bits.

Two things have to be true to use embedded storage:
- Accessed values fit into 64 bits.
- The accessor is initialized with a value.

An example is the Int accessor constructed with an integer value. An optimization is to use the 64 bits that could point to an adaptor as the integer storage, avoiding the overhead of using an adaptor.

When necessary, accessors validate values being set, ensuring they fit the specific type’s properties. For example, the Int accessor checks that setting a value does not cause overflow for an integer’s specified storage.

An Accessor base class from which all concrete accessor classes derive includes the following methods:
- A virtual method that returns the accessor’s data type.
- A method that sets the accessor into read-only mode. Once set to read-only, the accessor remains read-only for its lifetime.
- A method that indicates if the accessor is read-only.

All update methods on concrete accessors check if the accessor is read-only, and if so report the error: “Unable to update a read-only value.”

# Adaptors

Concrete accessors provide the public API for working with their corresponding values, but when not using embedded storage, defer to adaptors for value access and manipulation. For example, the ByteString accessor has set and get methods for updating and reading a byte string value, but when initialized with a byte string adaptor, it defers to it. 

Data providers will create concrete adaptors that derive from data-type-specific adaptor base classes. Data providers will be introduced in a later phase; for this phase, unit tests will create their own mock adaptors to test both a concrete accessor and its corresponding adaptor interface.

# Int Accessor

The Int accessor inherits from accessor and provides the public interface for signed integer values.

The Int accessor works with either embedded storage or a unique pointer to an Int adaptor.

The Int accessor has the following constructors:
- A constructor that takes a 64-bit integer value; it stores that value in embedded storage and sets its stored integer type pointer to the predefined type int64().
- A constructor that takes a unique pointer to an Int adaptor and a shared pointer to an integer type; it sets its stored integer type pointer to the passed-in integer type and sets its adaptor pointer to the passed-in Int adaptor. An error is reported if the passed-in integer type is not access level: “Integer type must be access level.”
- A copy constructor that copies the other’s value into embedded storage.
- A move constructor that copies into embedded storage when the other is in embedded mode; otherwise moves the other’s adaptor pointer.

The Int accessor has no default constructor.

The Int accessor has the following operators:
- A comparison operator that includes equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- An assignment operator that, when in embedded mode, copies the other’s value into embedded storage; otherwise, copies the other using its get method.

The Int accessor has no assignment move operator.

The Int accessor has the following methods:
- data_type: override method that returns the accessor’s integer type.
- integer_type: returns the accessor’s integer type.
- set: takes a signed 64-bit integer and checks that its value does not cause overflow according to the integer type’s storage specification, and reports an error if so: “Value {} is out of {} storage range of {} to {}.”, substituting the value being set, the integer’s storage, and the minimum and maximum values for that storage. If there is no error, it sets the value in embedded storage when in embedded storage mode; otherwise, it calls set on the adaptor, passing the stored integer data type and the signed 64-bit integer parameter.
- get: when in embedded storage mode, returns that embedded storage; otherwise, returns the result of calling the adaptor’s get method passing in the stored integer data type.


# Int Adaptor

The Int adaptor is an abstract base class and has the following methods:
- set: a pure virtual method that takes an integer type and a signed 64-bit integer, overridden by concrete integer adaptors.
- get: a pure virtual method that takes an integer type and returns a signed 64-bit integer, overridden by concrete integer adaptors.

# UInt Accessor

The UInt accessor inherits from accessor and provides the public interface for unsigned integer values.

The UInt accessor works with either embedded storage or a unique pointer to a UInt adaptor.

The UInt accessor has the following constructors:
- A constructor that takes a 64-bit unsigned integer value; it stores that value in embedded storage and sets its stored integer type pointer to the predefined type uint64().
- A constructor that takes a unique pointer to a UInt adaptor and a shared pointer to an integer type; it sets its stored pointer to the passed-in integer type and sets its adaptor pointer to the passed-in UInt adaptor. An error is reported if the passed-in integer type is not access level: “Integer type must be access level.”
- A copy constructor that copies the other’s value into embedded storage.
- A move constructor that copies into embedded storage when the other is in embedded mode; otherwise moves the other’s adaptor pointer.

The UInt accessor has no default constructor.

The Uint accessor has the following operators:
- A comparison operator that includes equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- An assignment operator that, when in embedded mode, copies the other’s value into embedded storage; otherwise, copies the other using its get method.

The UInt accessor has no assignment move operator.

The UInt accessor has the following methods:
- data_type: override method that returns the accessor’s integer type.
- integer_type: returns the accessor’s integer type.
- set: takes an unsigned 64-bit integer and checks that its value does not cause overflow according to the integer data type’s storage specification, and reports - an error if so: “Value {} is out of {} storage range of 0 to {}.”, substituting the value being set, the integer’s storage, and the maximum values for that storage. If there is no error, it sets the value in embedded storage when in embedded storage mode; otherwise, it calls set on the adaptor, passing the stored integer data type and the unsigned 64-bit number parameter.
- get: when in embedded storage mode, returns that embedded storage; otherwise, returns the result of calling the adaptor’s get method passing in the stored integer data type.

# UInt Adaptor

The UInt adaptor is an abstract base class and has the following methods:
- set: a pure virtual method that takes an integer type and an unsigned 64-bit integer, overridden by concrete unsigned integer adaptors.
- get: a pure virtual method that takes an integer type and returns an unsigned 64-bit integer, overridden by concrete unsigned integer adaptors.

# Float Accessor

The Float accessor inherits from accessor and provides the public interface for float values.

The Float accessor works with either embedded storage or a unique pointer to a Float adaptor.

The Float accessor has the following constructors:
- A constructor that takes a 64-bit float value; it stores that value in embedded storage and sets its stored float type pointer to the predefined type float64().
- A constructor that takes a unique pointer to a Float adaptor and a shared pointer to a float type; it sets its stored float type pointer to the passed-in float type and sets its adaptor pointer to the passed-in Float adaptor. An error is reported if the passed-in float type is not access level: “Float type must be access level.”
- A copy constructor that copies the other’s value into embedded storage.
- A move constructor that copies into embedded storage when the other is in embedded mode; otherwise moves the other’s adaptor pointer.

The Float accessor has no default constructor.

The Float accessor has the following operators:
- A comparison operator that includes equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- An assignment operator that, when in embedded mode, copies the other’s value into embedded storage; otherwise, copies the other using its get method.

The Float accessor has no assignment move operator.

The Float accessor has the following methods:
- data_type: override method that returns the accessor’s float type.
- float_type: returns the accessor’s float type.
- set: takes a 64-bit float and checks that its value does not cause overflow according to the float type’s storage specification, and reports an error if so: “Value {} is out of {} storage range of {} to {}.”, substituting the value being set, the float’s storage, and the minimum and maximum values for that storage. If there is no error, it sets the value in embedded storage when in embedded storage mode; otherwise, it calls set on the adaptor, passing the stored float  type and the 64-bit float parameter.
- get: when in embedded storage mode, returns that embedded storage; otherwise, returns the result of calling the adaptor’s get method passing in the stored float data type.

# Float Adaptor

The Float adaptor is an abstract base class and has the following methods:
- set: a pure virtual method that takes a float type and a 64-bit float, overridden by concrete float adaptors.
- get: a pure virtual method that takes a float type and returns a 64-bit float, overridden by concrete float adaptors.

