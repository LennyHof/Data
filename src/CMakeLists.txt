# The data_library static library: C++23 module interface units only.
add_library(data_library STATIC)

target_compile_features(data_library PUBLIC cxx_std_23)

set_target_properties(data_library PROPERTIES
    CXX_SCAN_FOR_MODULES ON
)

target_sources(data_library
    PUBLIC
        FILE_SET CXX_MODULES FILES
            types/type_id.cppm
            types/type_level.cppm
            types/storage.cppm
            types/compatibility.cppm
            types/data_type.cppm
            types/primitive_type.cppm
            types/composite_type.cppm
            types/data_type_category.cppm
            types/type.cppm
            types/primitive_types/integer_type.cppm
            types/primitive_types/float_type.cppm
            types/primitive_types/string_type.cppm
            types/composite_types/list_type.cppm
            types/composite_types/sequence_type.cppm
            types/categories/numeric_category.cppm
            types/categories/collection_category.cppm
            types/categories/sequenceable_category.cppm
)
