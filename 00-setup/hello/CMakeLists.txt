add_executable(hello main.cpp)
course_warnings(hello)

# A deliberately buggy program for the sanitizers lesson. Run it and read the report.
add_executable(buggy buggy.cpp)
