# Week 1 review quiz: Setup & how C++ builds

Answer from memory, write your answer below each question, then tell Claude "Week 01 quiz done".

---

**1. Predict.** Which stage fails, compiler or linker, and what's the message roughly?
```cpp
// main.cpp: math.cpp exists and defines square(), but it isn't in add_executable()
int square(int x);
int main() { return square(3); }
```
> Answer:

**2. Explain.** What's a *translation unit*?
> Answer:

**3. Find the bug.** This header is included from `a.cpp` and `b.cpp`. What error do you get, and
what are two ways to fix it?
```cpp
// util.hpp
#pragma once
int twice(int x) { return 2 * x; }
```
> Answer:

**4. Explain.** In CMake, what's the difference between `target_link_libraries(app PRIVATE lib)`
and `target_link_libraries(app PUBLIC lib)`? When does it matter?
> Answer:

**5. Predict.** What does `cmake --preset debug` do, and what does `cmake --build --preset debug` do?
Why are they two separate steps?
> Answer:

**6. Explain.** In `buggy.cpp`, what were the two bugs, and which sanitizer caught each one?
> Answer:

**7. Code review.** A teammate's header contains the line below. What do you tell them, and why?
```cpp
using namespace std;
```
> Answer:

**8. Practical.** Your program crashes with a segmentation fault. List the first three things you'd do.
> Answer:

**9. Explain.** Why does this course build with `-Wall -Wextra -Wconversion` and treat warnings as bugs?
> Answer:

**10. Your turn.** What was the most confusing thing this week? (Not graded. It decides what we revisit.)
> Answer:
