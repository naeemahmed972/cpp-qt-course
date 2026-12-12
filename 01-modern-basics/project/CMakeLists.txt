add_executable(csvstat main.cpp)
target_link_libraries(csvstat PRIVATE m01_exercises)   # reuse your tested functions
course_warnings(csvstat)
