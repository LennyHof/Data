# Purpose

Introduce the provider concept and the default provider. Additionally, add byte and UTF-8 string accessors and adaptors.

# String Accessors and Adaptors

## Byte String

The ByteString inherits from accessor and provides the public interface for byte string values.

ByteString works with a ByteString adaptor; there is no embedded storage option.

The ByteString accessor has the following constructors:
- A constructor that takes a shared pointer to a string type; it sets its stored string-type pointer to the passed-in string type and sets its adaptor pointer to one obtained from the default provider. An error is reported if the passed-in string type is null. An error is reported if the passed-in string type is not at access level: “String type must be access level.” An error is reported if the passed-in string type’s encoding is not Byte: “String type encoding must be Byte.”
- A constructor that takes a unique pointer to a ByteString adaptor and a shared pointer to a string type; it sets its stored string-type pointer to the passed-in string type and its adaptor pointer to the passed-in ByteString adaptor. Errors are reported if either the passed-in ByteString adaptor or string type is null. An error is reported if the passed-in string type is not access level: “String type must be access level.” An error is reported if the passed-in string type’s encoding is not Byte: “String type encoding must be Byte.”
- A copy constructor that copies the other’s string type, sets its adaptor pointer to one obtained from the default provider, and calls set on its adaptor, passing in the value from calling the other’s get.
- A move constructor that moves both the other’s string type and adaptor pointers.

The ByteString accessor has no default constructor.

The ByteString accessor has the following operators.
- A comparison operator that includes equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- An assignment operator that copies the other using its get method.

The ByteString accessor has no assignment move operator.

The ByteString accessor has the following methods:
- data_type: override method that returns the accessor’s string type.
- string_type: returns the accessor’s string type.
- set: takes a string view and checks that its value does not cause overflow according to the string type’s storage specification, and reports an error if so. If there is no error, it calls set on the adaptor, passing the stored string type and the string view parameter.
- get: returns the result of calling the adaptor’s get method, passing in the stored string data type.

## Byte String Adaptor

The ByteString adaptor is an abstract base class and has the following methods:
- set: a pure virtual method that takes a string type and a string view, overridden by concrete byte string adaptors.
- get: a pure virtual method that takes a string type and returns a string view, overridden by concrete byte string adaptors.

## Utf8 String

The Utf8String inherits from accessor and provides the public interface for UTF-8 string values.

Utf8String works with a Utf8String adaptor; it has no embedded storage option.

The Utf8String accessor has the following constructors:
- A constructor that takes a shared pointer to a string type; it sets its stored string-type pointer to the passed-in string type and sets its adaptor pointer to one obtained from the default provider. An error is reported if the passed-in string type is null. An error is reported if the passed-in string type is not at access level: “String type must be access level.” An error is reported if the passed-in string type’s encoding is not Utf8: “String type encoding must be Utf8.”
- A constructor that takes a unique pointer to a ByteString adaptor and a shared pointer to a string type; it sets its stored string-type pointer to the passed-in string type and its adaptor pointer to the passed-in ByteString adaptor. Errors are reported if either the passed-in ByteString adaptor or string type is null. An error is reported if the passed-in string type is not access level: “String type must be access level.” An error is reported if the passed-in string type’s encoding is not Utf8: “String type encoding must be Utf8.”
- A copy constructor that copies the other’s string type, sets its adaptor pointer to one obtained from the default provider, and calls set on its adaptor, passing in the value from calling the other’s get.
- A move constructor that moves both the other’s string type and adaptor pointers.

The Utf8String accessor has no default constructor.

The Utf8String accessor has the following operators.
- A comparison operator that includes equal, not equal, less than, less than or equal, greater than, and greater than or equal.
- An assignment operator that copies the other using its get method.

The Utf8String accessor has no assignment move operator.

The Utf8String accessor has the following methods:
- data_type: override method that returns the accessor’s string type.
- string_type: returns the accessor’s string type.
- set: takes a UTF-8 string view and checks that its value does not cause overflow according to the string type’s storage specification, and reports an error if so. If there is no error, it calls set on the adaptor, passing the stored string data type and the string view parameter.
- get: returns the result of calling the adaptor’s get method, passing in the stored string data type.

## Utf8 String Adaptor

The Utf8String  adaptor is an abstract base class and has the following methods:
- set: a pure virtual method that takes a string type and an UTF-8 string view, overridden by concrete Utf8String adaptors.
- get: a pure virtual method that takes a string type and returns a UTF-8 string view, overridden by concrete Utf8String adaptors.

# Data Type For Updates

The following types are to be added to the data-type-for method:
|     C++ Type       |  Data Type    |
|--------------------|---------------|
| std::string_view   | byteString()  |
| std::u8string_view | utf8String()  |

# Value Updates

These updates add ByteString and Utf8String to Value’s concrete accessor support.

## Added accessor ID correlations:

ByteString corresponds to the ByteString accessor ID.

Utf8String corresponds to the Utf8String accessor ID.

## Copy Constructor

Add support for copying ByteString and Utf8String accessors.

## Constructor Taking a Data Type

Add support for creating ByteString and Utf8String accessors.

## Copy Assignment

Add support for copying ByteString and Utf8String accessors.

## ‘as’ Method

Add support for returning ByteString and Utf8String accessors from Value’s ‘as’ method.

# Provider

Provider is an abstract base class that defines factory functions for concrete adaptors.

Provider’s purpose is to adapt different data sources to the Data library’s API. The default data provider is the only concrete provider in the Data library, but you can develop additional ones externally to adapt external data sources, such as various databases.

These are the provider’s initial create methods:
- create_byte_string_adaptor: takes a string type parameter and returns a unique pointer to a ByteString adaptor.
- create_utf8_string_adaptor: takes a string type parameter and returns a unique pointer to a Utf8String adaptor.

Additional create methods will be added as additional data-type-specific adaptor interfaces are introduced.

# Default Provider

The default provider provides temporary data and, since it is stateless, is a predefined object accessible via a default_provider function that needs no thread synchronization.

The default provider will initially override the following provider’s create methods:
- create_byte_string_adaptor: takes a string type parameter and returns a unique pointer to a default ByteString adaptor.
- create_utf8_string_adaptor: takes a string type parameter and returns a unique pointer to a default Utf8String adaptor.

# Default Provider Adaptors

## Default ByteString Adaptor

Uses a standard string as its storage.

This adaptor is constructed with a string type and initializes its string storage according to the string type’s storage as follows:
- FixedSize: instructs the string storage to resize to the fixed size value.
- FixedCapacity or InitialCapacity: instructs the string storage to reserve the fixed or initial capacity value.

This adaptor overrides get and set and directs them to the string storage.

## Default Utf8String Adaptor

Uses a standard string as its storage.

This adaptor is constructed with a string type and initializes its UTF-8 string storage according to the string type’s storage as follows:
- FixedCapacity or InitialCapacity: instructs the string storage to reserve the fixed or initial capacity value.

Note that the FixedSize case does not apply, as fixed size for UTF-8 strings does not make sense; therefore, the string type prohibits combining UTF-8 encoding with FixedSize storage, and this case will not occur.

This adaptor overrides get and set and directs them to the UTF-8 string storage.