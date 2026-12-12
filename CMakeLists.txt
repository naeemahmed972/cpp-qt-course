cmake_minimum_required(VERSION 3.28)
project(CppProCourse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # strict ISO C++, no GNU extensions
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets clangd/clang-tidy understand the code

include(cmake/CourseWarnings.cmake)

enable_testing()
find_package(GTest REQUIRED)
include(GoogleTest)

add_subdirectory(00-setup/hello)
add_subdirectory(01-modern-basics/exercises)
add_subdirectory(01-modern-basics/project)
