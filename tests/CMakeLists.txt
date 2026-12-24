# GoogleTest (pinned tag) via FetchContent, registered with CTest.
include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(data_library_tests
    unit/type_identity_tests.cpp
    unit/type_level_tests.cpp
    unit/type_hierarchy_tests.cpp
    unit/factory_result_tests.cpp
    unit/accessor_id_tests.cpp
    unit/description_cache_tests.cpp
    unit/integer_type_tests.cpp
    unit/float_type_tests.cpp
    unit/string_type_tests.cpp
    unit/list_type_tests.cpp
    unit/sequence_type_tests.cpp
    unit/boolean_type_tests.cpp
    unit/decimal_type_tests.cpp
    unit/date_type_tests.cpp
    unit/time_type_tests.cpp
    unit/date_time_type_tests.cpp
    unit/duration_type_tests.cpp
    unit/set_type_tests.cpp
    unit/map_type_tests.cpp
    unit/type_as_tests.cpp
    unit/values_comparable_tests.cpp
    unit/category_tests.cpp
    unit/compatibility_tests.cpp
    unit/predefined_types_tests.cpp
    unit/accessor_contract_tests.cpp
    unit/int_accessor_tests.cpp
    unit/uint_accessor_tests.cpp
    unit/float_accessor_tests.cpp
    unit/data_type_for_tests.cpp
    unit/value_tests.cpp
    unit/provider_tests.cpp
    unit/default_provider_tests.cpp
    unit/byte_string_accessor_tests.cpp
    unit/utf8_string_accessor_tests.cpp
)

target_link_libraries(data_library_tests
    PRIVATE
        data_library
        GTest::gtest_main
)

set_target_properties(data_library_tests PROPERTIES
    CXX_SCAN_FOR_MODULES ON
)

include(GoogleTest)
gtest_discover_tests(data_library_tests)
