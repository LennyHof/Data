# The data_library static library.
# Module interface units and internal partitions (.cppm) go in the
# CXX_MODULES file set; module implementation units (.cpp) are ordinary
# sources.
add_library(data_library STATIC)

target_compile_features(data_library PUBLIC cxx_std_23)

set_target_properties(data_library PROPERTIES
    CXX_SCAN_FOR_MODULES ON
)

target_sources(data_library
    PUBLIC
        FILE_SET CXX_MODULES FILES
            types/type_id.cppm
            types/accessor_id.cppm
            types/type_level.cppm
            types/compatibility.cppm
            types/detail/detail.cppm
            types/detail/lazy_description.cppm
            types/detail/diagnostics.cppm
            types/storage.cppm
            types/ordering.cppm
            types/time_mode.cppm
            types/data_type.cppm
            types/data_type_for.cppm
            types/primitive_type.cppm
            types/composite_type.cppm
            types/data_type_category.cppm
            types/type.cppm
            types/primitive_types/integer_type.cppm
            types/primitive_types/float_type.cppm
            types/primitive_types/string_type.cppm
            types/primitive_types/boolean_type.cppm
            types/primitive_types/decimal_type.cppm
            types/primitive_types/date_type.cppm
            types/primitive_types/time_type.cppm
            types/primitive_types/date_time_type.cppm
            types/primitive_types/duration_type.cppm
            types/composite_types/list_type.cppm
            types/composite_types/sequence_type.cppm
            types/composite_types/set_type.cppm
            types/composite_types/map_type.cppm
            types/categories/numeric_category.cppm
            types/categories/collection_category.cppm
            types/categories/sequenceable_category.cppm
            values/accessor.cppm
            values/primitives/int.cppm
            values/primitives/uint.cppm
            values/primitives/float.cppm
            values/primitives/byte_string.cppm
            values/primitives/utf8_string.cppm
            values/value.cppm
            provider/provider.cppm
            provider/default_provider.cppm
            provider/adaptors/primitive_adaptors/int_adaptor.cppm
            provider/adaptors/primitive_adaptors/uint_adaptor.cppm
            provider/adaptors/primitive_adaptors/float_adaptor.cppm
            provider/adaptors/primitive_adaptors/byte_string_adaptor.cppm
            provider/adaptors/primitive_adaptors/utf8_string_adaptor.cppm
            provider/default_provider_adaptors/default_byte_string_adaptor.cppm
            provider/default_provider_adaptors/default_utf8_string_adaptor.cppm
    PRIVATE
        types/type_id.cpp
        types/accessor_id.cpp
        types/storage.cpp
        types/ordering.cpp
        types/time_mode.cpp
        types/data_type.cpp
        types/data_type_category.cpp
        types/type.cpp
        types/primitive_types/integer_type.cpp
        types/primitive_types/float_type.cpp
        types/primitive_types/string_type.cpp
        types/primitive_types/boolean_type.cpp
        types/primitive_types/decimal_type.cpp
        types/primitive_types/date_type.cpp
        types/primitive_types/time_type.cpp
        types/primitive_types/date_time_type.cpp
        types/primitive_types/duration_type.cpp
        types/composite_types/list_type.cpp
        types/composite_types/sequence_type.cpp
        types/composite_types/set_type.cpp
        types/composite_types/map_type.cpp
        types/categories/numeric_category.cpp
        types/categories/collection_category.cpp
        types/categories/sequenceable_category.cpp
        values/accessor.cpp
        values/primitives/int.cpp
        values/primitives/uint.cpp
        values/primitives/float.cpp
        values/primitives/byte_string.cpp
        values/primitives/utf8_string.cpp
        values/value.cpp
        provider/default_provider.cpp
        provider/default_provider_adaptors/default_byte_string_adaptor.cpp
        provider/default_provider_adaptors/default_utf8_string_adaptor.cpp
)
