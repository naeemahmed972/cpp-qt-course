# Lesson 00.2: CMake essentials

CMake doesn't build anything itself. It **generates** build files for a real build tool (Ninja
in this course), then you build with those. Qt 6 officially uses CMake, so every Qt freelance
job you take will involve reading and editing `CMakeLists.txt`.

## The mental model: *targets* and their properties

Modern CMake is about **targets** (an executable or a library) and the **properties** attached to
them. Avoid old global commands like `include_directories()` and `add_definitions()`. They're
the CMake equivalent of global variables.

```cmake
cmake_minimum_required(VERSION 3.28)
project(Demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# A library target
add_library(mathlib STATIC math.cpp)
target_include_directories(mathlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# An executable target that uses it
add_executable(app main.cpp)
target_link_libraries(app PRIVATE mathlib)   # also gives app mathlib's PUBLIC include dirs
```

### PUBLIC vs PRIVATE vs INTERFACE

| Keyword | Used by this target? | Passed on to targets that link this one? |
|---|---|---|
| `PRIVATE` | ✅ | ❌ |
| `PUBLIC` | ✅ | ✅ |
| `INTERFACE` | ❌ | ✅ |

Rule of thumb: if a header *of your library* includes something, it's `PUBLIC`. If only your
`.cpp` files need it, it's `PRIVATE`.

## The commands you'll use 95% of the time

```cmake
add_executable(name a.cpp b.cpp)
add_library(name STATIC|SHARED a.cpp)
target_link_libraries(name PRIVATE other Qt6::Widgets GTest::gtest_main)
target_include_directories(name PUBLIC include/)
target_compile_options(name PRIVATE -Wall)
target_compile_definitions(name PRIVATE APP_VERSION="1.0")
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_subdirectory(folder)       # runs folder/CMakeLists.txt
```

## How this course's build is organized

Open the top-level [`CMakeLists.txt`](../../CMakeLists.txt) and read it. Note that:

- It sets C++23 and **disables compiler extensions**, so your code is portable ISO C++ that also
  compiles with MSVC on Windows (clients often need Windows builds).
- `course_warnings(target)` comes from [`cmake/CourseWarnings.cmake`](../../cmake/CourseWarnings.cmake),
  a small CMake *function*. Read the comment next to each warning.
- Each module adds itself with `add_subdirectory(...)`.

### Presets

[`CMakePresets.json`](../../CMakePresets.json) stores named configurations, so nobody has to
remember long command lines:

```bash
cmake --preset debug              # configure into build/debug (with sanitizers)
cmake --build --preset debug      # build
ctest --preset debug              # run tests
cmake --preset release && cmake --build --preset release   # optimized build
```

Building **out-of-source** (into `build/`) keeps your source folder clean. `build/` is in
`.gitignore` and can be deleted at any time.

## Tests with GoogleTest

Look at [`01-modern-basics/exercises/CMakeLists.txt`](../../01-modern-basics/exercises/CMakeLists.txt):

```cmake
add_library(m01_exercises STATIC exercises.cpp)         # your code
add_executable(m01_tests tests.cpp)                     # the tests
target_link_libraries(m01_tests PRIVATE m01_exercises GTest::gtest_main)
gtest_discover_tests(m01_tests)                         # register each TEST with ctest
```

Putting the code under test into a **library** and linking it to both the tests and the real
program is the standard professional layout. You'll see it in almost every serious project.

## ✍️ Exercise

In a scratch folder, write a `CMakeLists.txt` for the `math.hpp`/`math.cpp`/`main.cpp` example
from lesson 1 that uses a `mathlib` library target. Build it with:

```bash
cmake -S . -B build -G Ninja && cmake --build build && ./build/app
```

Then delete `PUBLIC` from `target_include_directories` and see what breaks. Can you explain why?
