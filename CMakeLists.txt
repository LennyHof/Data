# Top-level project for the Data Library type system.
# Requires CMake 3.28+ for first-class C++23 named-module support.
cmake_minimum_required(VERSION 3.28)

project(data_library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)
