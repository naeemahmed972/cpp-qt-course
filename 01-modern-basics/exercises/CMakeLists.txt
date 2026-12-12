# Your code lives in a library so both the tests and the csvstat project can use it.
add_library(m01_exercises STATIC exercises.cpp)
target_include_directories(m01_exercises PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
course_warnings(m01_exercises)

add_executable(m01_tests tests.cpp)
target_link_libraries(m01_tests PRIVATE m01_exercises GTest::gtest_main)
course_warnings(m01_tests)
gtest_discover_tests(m01_tests)
