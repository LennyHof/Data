# Stack
Use C++ 23. Use CMake to build and test with Google Test, targeting Visual Studio Code. 

# Modules
Prefer modules over header files, using the .cppm extension. 

Place definitions used by multiple modules and that are not part of the public interface into internal partitions with the .cppm extension.

Place non-trivial method/function definitions in module implementation units with the .cpp extension.

Do not import std. 

Place each class in its own module, and organize modules for concrete primitive types, concrete composite types, and concrete data type categories into folders by base type. 

Do not create a phase1 folder.

Place predefined/prebuilt type constants in their respective concrete type modules.

# Concepts
Use concepts whenever applicable. 

# Type Construction
Prevent copying Type objects (delete copy constructor and assignment operator), as they will always be wrapped in shared pointers and passed around as shared pointers. 

Have type objects own their category or data type using unique pointers, as they will never be copied.

Have all factory functions for creating concrete types return a shared pointer to a type object, not a type object.

Have each concrete type compute its type level in its constructor, since it doesn't change after that. 

Have data type and data type category objects compute their description via one-time initialization on first use, since it isn't always used but, once used, doesn't need to be recomputed.

# Predefined/Prebuilt Types
Return predefined/prebuilt types as shared pointers of type objects. 

# Documentation
Format API documentation in Doxygen format.  Do not include references to the specification in Doxygen comments, such as “ (FR-006)”. You may include such references in implementation comments.

# Misc.
Refer to “initial types” as “supported types”.

Use “type_id_name” instead of “short_name” for returning a given TypeId’s name, and refer to it as “type ID name” instead of “short name” in comments. 

Don’t provide a short_name method on Type, since you can get the name from its type ID via type_id_name.