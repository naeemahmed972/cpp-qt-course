# Module 01: From C++98 to Modern C++ (Week 2)

You learned C++98. The language has changed a lot since then. C++11 was so big it felt like a new
language, and C++14/17/20/23 kept improving it. Code that looked normal in 1998 now looks
*unprofessional* to clients reviewing your work. This module upgrades your everyday habits.

## Lessons (in order)

| # | Lesson | Exercises (tests named) |
|---|---|---|
| 1 | [auto, brace initialization, nullptr, enum class](lessons/01-auto-init-enums.md) | `Lesson1.*` |
| 2 | [References, const-correctness, strings and string_view](lessons/02-references-const-strings.md) | `Lesson2.*` |
| 3 | [Containers, range-for, structured bindings](lessons/03-containers-loops-bindings.md) | `Lesson3.*` |
| 4 | [constexpr, lambdas, optional, std::format](lessons/04-constexpr-lambdas-optional-format.md) | `Lesson4.*` |

Then build the project: [csvstat v0.1](project/README.md).

## How to work

1. Read a lesson and **type** its examples into a scratch file and run them.
2. Implement that lesson's functions in [`exercises/exercises.cpp`](exercises/exercises.cpp).
   (`factorial` is in [`exercises.hpp`](exercises/exercises.hpp) because `constexpr` functions live in headers.)
3. Build and run only that lesson's tests:
   ```bash
   cmake --build --preset debug && ./build/debug/01-modern-basics/exercises/m01_tests --gtest_filter='Lesson1.*'
   ```
   Or in Qt Creator: **Test Results** pane, then right-click a test and choose **Run This Test**.
4. **Zero warnings** is part of "done". Warnings are shown in the Issues pane (Alt+1).

## Your C++98 habits → Modern replacements (cheat sheet)

| C++98 habit | Modern C++ | Why |
|---|---|---|
| `NULL` or `0` for pointers | `nullptr` | Type-safe. `NULL` is just an integer |
| `enum Color { Red };` | `enum class Color { Red };` | Scoped, no implicit conversion to `int` |
| `typedef std::vector<int> Vec;` | `using Vec = std::vector<int>;` | Readable, and works with templates |
| `std::vector<int>::iterator it = v.begin();` | `auto it = v.begin();` | Less noise, no type mistakes |
| `for (int i = 0; i < v.size(); i++)` | `for (const auto& x : v)` | No index bugs, no signed/unsigned warnings |
| `int a = 5; int arr[3] = {1,2,3};` | `int a{5}; std::array<int,3> arr{1,2,3};` | Brace init catches narrowing |
| `(int)x` | `static_cast<int>(x)` | Visible, searchable, and the compiler checks it |
| `#define PI 3.14159` | `constexpr double pi = 3.14159;` (or `std::numbers::pi`) | Typed, scoped, debuggable |
| `printf("%d %s", n, s.c_str())` | `std::println("{} {}", n, s)` | Type-safe, no format/argument mismatch |
| `const char*` / `const std::string&` parameters for read-only text | `std::string_view` | Accepts both, no copies |
| Returning `-1` or `NULL` to mean "no result" | `std::optional<T>` | The type itself says "may be empty" |
| `pair.first`, `pair.second` | `auto [key, value] = pair;` | Named, readable |
| Function objects (functors) for `std::sort` | Lambdas `[](int a, int b) { return a > b; }` | Inline and short |
| `new` / `delete` | Containers and smart pointers (Module 03) | No leaks |

## ✅ Done when

- [ ] All `Lesson1`–`Lesson4` tests pass: `ctest --preset debug -R Lesson`
- [ ] The build has **zero warnings**
- [ ] `csvstat` produces the exact output from its README
- [ ] Freelance task for week 2 is done ([freelance/README.md](../freelance/README.md))
- [ ] Week 2 review quiz done (Claude writes it when you finish the module)
- [ ] Tell Claude **"Module 01 done"** for a code review and quiz
