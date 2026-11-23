# Stack
Use C++ 23. Use CMake to build and test with Google Test, targeting Visual Studio Code. 

# Modules
Prefer modules over header files, using the .cppm extension. 

Place definitions used by multiple modules and that are not part of the public interface into internal partitions with the .cppm extension.

Place non-trivial method/function definitions in module implementation units with the .cpp extension.

Do not import std. 

Place each class in its own module, and organize modules for concrete primitive types, concrete composite types, and concrete data type categories into folders by base type. 

Place predefined/prebuilt type constants in their respective concrete type modules.

# Concepts
Use concepts whenever applicable. 

# Documentation
Format API documentation in Doxygen format.  Do not include references to the specification in Doxygen comments, such as “ (FR-006)”. You may include such references in implementation comments.

