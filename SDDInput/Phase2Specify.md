# Purpose

To improve type usability and to extend the number of concrete data types.

# Type Improvements

## Accessing a Type Object’s Concrete Type

Type object users often need to access the type object's concrete data type or data type category to learn of its specific property values. This feature adds a method to the type class that casts the type object’s content to a provided concrete type:

An “as” generic method that takes a concrete data type or concrete data type category as its generic parameter, compares that generic parameter’s type id to that of the type, when matching downcasts the stored data type to that of the generic parameter, and when not matching throws an exception stating that the type is (the type’s type id name) not (the generic parameter’s type id name). For example: “Type object’s type is List, not Integer.”

## Values are Comparable

All concrete types indicate whether values of that type are comparable; that is, they can be determined to be less than, equal to, or greater than another.

The values-are-comparable values for the existing data types are as follows:
- Integer: true
- Float: true
- String: true
- Sequence: false
- List: true

Values-are-comparable for the new data types are explained in their descriptions.

The values-are-comparable for existing data type categories are as follows:
- Numeric: true
- Collection: true when it has a specified element type and that type’s values are comparable; false otherwise.
- Sequenceable: false

# Type ID Additions

The type-id enumeration is to be updated to the following labels:
- Boolean
- Integer
- Float
- Decimal
- String
- Date
- Time
- DateTime
- Duration
- List
- Set
- Map
- Sequence
- Numeric
- Collection
- Sequenceable

The to-string function is  to be updated to return a stable name of the typeId based on its label:
- Boolean: “Boolean”
- Integer: “Integer”
- Float: “Float”
- Decimal: “Decimal”
- String: “String”
- Date: “Date”
- Time: “Time”
- DateTime: “DateTime”
- Duration: “Duration”
- List: “List”
- Set: “Set”
- Map: “Map”
- Sequence: “Sequence”
- Numeric: “Numeric”
- Collection: “Collection”
- Sequenceable: “Sequenceable”

# New Primitive Types

## Boolean Type

A boolean type object represents a value that can either be 'true' or 'false'.

A provided boolean type is always considered compatible with a provided boolean type.

A Boolean type’s type level is always Access.

The boolean type exposes the following prebuilt boolean type objects:
- type: a boolean type.

This prebuilt boolean type object is returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: boolean values are comparable.

## Decimal Type

A decimal type object represents an exact signed number with two optional properties: precision and scale.
- Precision: The total number of digits in a number (including both the left and right sides of the decimal point). When provided, this is a non-zero unsigned whole number. Unsigned is enforced by design, and attempting to set precision to zero results in the error: “A decimal’s precision has to be greater than or equal to 1”.
- Scale: The number of digits strictly to the right of the decimal point (the fractional part). When provided, this is an unsigned whole number enforced by design.

If, during a decimal type’s construction, precision is specified but not scale, the system assigns a scale value of zero, so it becomes specified as well. If scale is specified but not precision, the system reports the error: “Must specify a precision when specifying a scale.“. There is no circumstance where only one of precision and scale is defined after construction.

If a specified scale is greater than a specified precision, the system reports the error: “The scale %1 is greater than the precision %2.” %1 is replaced with the specified scale, and %2 is replaced with the specified precision.

If the specified precision is greater than 65, the system reports the error: “The precision %1 is greater than the maximum precision of 65.” %1 is replaced with the specified precision.

The decimal type’s interface also includes integer digits: 
- Integer digits: derived from precision and scale, the number of digits to the left of the decimal point, calculated as precision - scale. This value is optional and only exists if both precision and scale have been specified.

The integer digits value is calculated once during a decimal type object’s construction, as it does not change after that.

For example, for a number defined with precision 5 and scale 2 (like 123.45): 
- Precision (5): There are 5 total digits (1, 2, 3, 4, 5). 
- Scale (2): There are 2 digits after the decimal point (4, 5). 
- Integer Digits (5 - 2 = 3): There are up to 3 digits before the decimal point (1, 2, 3), meaning the maximum value this type can hold is 999.99

A provided decimal type is considered compatible with a required decimal type as follows:
- If the required decimal type does not specify precision, they are compatible.
- If the required decimal type specifies precision but the provided decimal type does not, they are incompatible.
- If both the required and provided decimal types specify precision and scale, they are compatible if the provided decimal type’s precision and scale are both less than or equal to those of the required decimal type.

A decimal type’s type level is Access if both its precision and scale are provided; otherwise, Compare.

The decimal type exposes the following prebuilt decimal type objects:
- type: a decimal without a defined precision or scale.

This prebuilt decimal type object is returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: decimal values are comparable.

## Date Type

A date type object represents a date on a calendar.

A provided date type is always considered compatible with a provided date type.

A date type’s type level is always Access.

The date type exposes the following prebuilt date type object:
- type: a date type.

This prebuilt date type object is returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: date values are comparable.

## Time Type

A time type object represents a time of day and has one optional time mode property:
- Time mode: one of Local or Zoned.

A provided time type is considered compatible with a required time type as follows:
- If the required time type does not specify a time mode, they are compatible.
- If the required time type specifies a time mode but the provided time type does not, they are incompatible.
- If both the required and provided time types specify a time mode, they are compatible if the time modes match.
- A time type’s type level is Access if its time mode is provided; Compare otherwise.

The time type exposes the following prebuilt time type objects:
- type: a time type without a defined time mode.
- local time: a time type with a local time mode.
- zoned time: a time type with a zoned time mode.

All of these prebuilt time type objects are returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: time values are comparable.

# Date Time Type

A date-time type object represents a calendar date plus the time of day and has one optional time mode property:
- Time mode: one of Local or Zoned.

A provided date-time type is considered compatible with a required date-time type as follows:
- If the required date-time type does not specify a time mode, they are compatible.
- If the required date-time type specifies a time mode but the provided date-time type does not, they are incompatible.
- If both the required and provided date-time types specify a time mode, they are compatible if the time modes match.
- A date-time type’s type level is Access if its time mode is provided; Compare otherwise.

The date-time  type exposes the following prebuilt date-time type objects:
- type: a date-time type without a defined time mode.
- local date time: a date-time type with a local time mode.
- zoned date time: a date-time type with a zoned time mode.

All of these prebuilt date-time type objects are returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: date-time type values are comparable.

## Duration Type

A duration type object represents a time difference, i.e., a temporal amount in specified units that represents the difference in time between two temporal instants. It only captures the amount of time between two temporal instants; it does not capture a start time and an end time. A temporal duration value can be negative, zero, or positive.

A duration type object has two optional properties: duration unit group and duration resolution:
- Duration unit group: one of year-to-month or day-to-second.
- Duration resolution: one of year, month, day, hour, minute, second, millisecond, microsecond, or nanosecond. 

The system reports an error if duration resolution is specified, but no duration unit group is specified: “Duration resolution specified without a specified duration unit group.”

The system reports an error if the provided duration unit group is year-to-month and the provided duration resolution is day, hour, minute, second, millisecond, microsecond, or nanosecond: “Duration resolution %1 is not compatible with a year-to-month duration.” %1 is replaced with the specified duration resolution.

The system reports an error if the provided duration unit group is day-to-second and the provided duration resolution is year or month: “Duration resolution %1 is not compatible with a day-to-second duration.” %1 is replaced with the specified duration resolution.

A provided duration type is considered compatible with a required duration type as follows:
- If the required duration type does not specify a duration unit group, they are compatible.
- If the required duration type specifies a duration unit group but the provided duration type does not, they are incompatible.
- If both the required and provided duration types specify a duration unit group, they are compatible if the duration groups match and their duration resolutions are compatible as follows: if the required duration type does not specify a duration resolution, then they are compatible; if the required duration type does specify a duration resolution but the provided duration type does not, they are incompatible; otherwise, they are compatible if the provided resolution is equal to or greater than the required resolution.

A duration type’s type level is Access if its duration unit group is provided; Compare otherwise.

The duration  type exposes the following prebuilt duration type objects:
- type: a duration type without a defined duration unit group or duration resolution.
- year to month: a duration type with a year-to-month duration unit group.
- day to second: a duration type with a day-to-second duration unit group.

All of these prebuilt duration type objects are returned wrapped in a reference-counted pointer to the base type.

Values-are-comparable: duration values are comparable.

# New Composite Types

## Set Type

A set type represents a grouping of unique values that are of a specific data type. 

A set type has two optional properties: 
- Element type: the type of the set’s elements.
- Element Ordering: one of Ordered or Unordered.

The system reports an error if an ordered set is specified and the specified element type is not comparable: “An ordered set requires an element type that is comparable, but the specified element type %1 is not supported for comparison.” %1 is replaced with the specified element type’s type ID name.

A provided set type is considered compatible with a required set type as follows:
- If the required set type specifies neither element type nor element ordering, they are compatible.
- If the required set type specifies an element type but the provided set type does not, they are incompatible.
- If the required set type specifies element ordering but the provided set type does not, they are incompatible.
- If both the required and provided set types specify an element type, they are compatible only if the provided set type’s element type is compatible with the required set type’s element type.
- If both the required and provided set types specify element ordering, they are compatible only if the ordering matches.

A set type’s type level is Access if both its element type and element ordering are specified and the element type’s type level is Access; otherwise, it is Compare.

The set type exposes the following prebuilt set type objects:
- type: a set without a defined element type or ordering.
- Ordered set: an ordered set without a defined element type.
- Unordered set: an unordered set without a defined element type.

Values-are-comparable: A set value is comparable if ordered, has a specified element type, and its values are comparable; otherwise, it is not comparable.

## Map Type

A map type object represents an ordered or unordered grouping of unique keys that lead to other, potentially non-unique, values.

A map type has three optional properties: 
- Key type: the type of the map’s keys.
- Value type: the type of the map’s values.
- Key ordering: one of Ordered or Unordered.

The system reports an error if an ordered map is specified and the specified key type is not comparable: “An ordered map requires a key type that is comparable, but the specified key type %1 is not supported for comparison.” %1 is replaced with the specified key type’s type ID name.

A provided map type is considered compatible with a required map type as follows:
- If the required map type specifies none of the map type, value type, or key ordering, they are compatible.
- If the required map type specifies a key type but the provided map type does not, they are incompatible.
- If the required map type specifies a value type but the provided map type does not, they are incompatible.
- If the required map type specifies key ordering but the provided map type does not, they are incompatible.
- If both the required and provided map types specify a key type, they are compatible only if the provided map type’s key type is compatible with the required map type’s key type.
- If both the required and provided map types specify a value type, they are compatible only if the provided map type’s value type is compatible with the required map type’s value type.
- If both the required and provided map types specify key ordering, they are compatible only if the ordering matches.

A map type’s type level is Access if all of its key type, value type, and key ordering are specified and the key and value types’ type level is Access; otherwise, it is Compare.

The map type exposes the following prebuilt map type objects:
- type: a map without a defined key type, value type, or ordering.
- Ordered map: an ordered map without a defined key or value type.
- Unordered map: an unordered map without a defined key or value type.

Values-are-comparable: a map value is comparable if it has a specified key and value type, and those types are comparable; otherwise, it is not comparable.

# Category Updates

The numeric category should now include the decimal type along with the existing integer and float types.

The collection category should now include set and map types along with the existing list type.

The sequenceable category should now include set and map types along with the existing sequence and list types.