# Lesson 01.4: `constexpr`, lambdas, `std::optional`, `std::format`

## 1. `constexpr`: compute at compile time

```cpp
constexpr double pi = 3.141592653589793;     // replaces #define PI
constexpr int buffer_size = 4 * 1024;

constexpr int square(int x) { return x * x; }

constexpr int a = square(12);   // computed by the COMPILER. The program just contains 144
int n = read_number();
int b = square(n);              // same function, evaluated at runtime when needed

static_assert(square(3) == 9);  // a test that runs at compile time. Bad code doesn't compile
```

- A `constexpr` **variable** must be computable at compile time.
- A `constexpr` **function** *can* run at compile time when its arguments are constants.
  Since C++14 it can contain loops, `if` statements and local variables.
- `constexpr` functions are implicitly `inline`, so they're **defined in headers**.
- For math constants, use `<numbers>`: `std::numbers::pi`, `std::numbers::e`.

> Why care? Embedded clients (MCUs, HMI boards) love work moved to compile time: lookup tables,
> CRC tables and unit conversions cost zero runtime.

## 2. Lambdas: small inline functions

```cpp
auto is_even = [](int n) { return n % 2 == 0; };
is_even(4);   // true
```

Anatomy: `[captures](parameters) { body }`.

```cpp
std::vector<int> v{1, 5, 10, 15};
int threshold{5};

// Capture by value [threshold], or by reference [&threshold]
auto above = std::ranges::count_if(v, [threshold](int x) { return x > threshold; });

// Custom sort order: descending
std::ranges::sort(v, [](int a, int b) { return a > b; });

// Sort structs by a member
struct Job { std::string name; double rate; };
std::vector<Job> jobs{{"Qt app", 40}, {"Bug fix", 25}};
std::ranges::sort(jobs, [](const Job& a, const Job& b) { return a.rate > b.rate; });
```

| Capture | Meaning |
|---|---|
| `[]` | Nothing captured |
| `[x]` | Copy of `x` |
| `[&x]` | Reference to `x`. Careful: the lambda must not outlive `x` |
| `[=]` / `[&]` | Everything used, by copy / by reference. Prefer listing names explicitly |
| `[this]` | Access members of the current object. **Very common in Qt** |

> 🧩 **Qt connection:** in Qt you'll write lambdas constantly:
> `connect(button, &QPushButton::clicked, this, [this] { save(); });`

**Note:** `std::ranges::count_if` returns a *signed* difference type, but your function returns
`std::size_t`. Convert explicitly with `static_cast<std::size_t>(...)`.

## 3. `std::optional<T>`: "a value, or nothing"

In C++98 people used magic values to signal "no result": `-1`, `NULL`, an `bool& ok`
out-parameter. `std::optional` puts the "maybe" into the type:

```cpp
#include <optional>

std::optional<int> find_index(const std::vector<int>& v, int target)
{
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] == target) return static_cast<int>(i);   // wraps automatically
    }
    return std::nullopt;                                   // "nothing"
}

if (auto idx = find_index(v, 10)) {           // contextually converts to bool
    std::println("found at {}", *idx);        // * or .value() to read it
}
int i = find_index(v, 99).value_or(-1);       // default if empty
```

- `*opt` and `opt->member` assume a value is present (UB if empty).
- `opt.value()` throws `std::bad_optional_access` if empty.
- `opt.has_value()` and `if (opt)` both check.
- Returning a struct: `return Stats{...};` or build a `Stats s;`, fill it, then `return s;`.

## 4. Parsing numbers properly: `std::from_chars`

C++98 options (`atoi`, `atof`, `stringstream`) silently accept garbage or are slow.
`std::from_chars` (`<charconv>`) is fast, doesn't allocate, and tells you exactly what happened:

```cpp
#include <charconv>

std::string_view text{"3.14xyz"};
double value{};
auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);

if (ec != std::errc{})               { /* not a number at all */ }
if (ptr != text.data() + text.size()) { /* parsed "3.14" but junk remains: "xyz" */ }
```

`ptr` points to the first character that **wasn't** consumed. For "exactly one number", check
both conditions.

## 5. `std::format` and `std::print`: modern formatted output

```cpp
#include <format>
#include <print>

std::string s = std::format("{} has {} items", "cart", 3);   // "cart has 3 items"
std::println("Hello, {}!", name);                            // print + newline (C++23)
std::println(stderr, "error: {}", msg);                      // print to stderr

std::format("{:.2f}", 3.14159);    // "3.14"       precision
std::format("{:>8}", "ab");        // "      ab"   right-align, width 8
std::format("{:<8}|", "ab");       // "ab      |"  left-align
std::format("{:^8}", "ab");        // "   ab   "   center
std::format("{:08.3f}", 3.5);      // "0003.500"   zero-padded
std::format("{:x}", 255);          // "ff"         hex
std::format("{:>12.3f}", 5.0);     // "       5.000"
```

Unlike `printf`, a wrong format/argument combination is a **compile error**, not a crash.

## 6. Computing statistics

For `compute_stats`, with *n* values:
- mean = sum / n
- population stddev = √( Σ (xᵢ − mean)² / n ), using `std::sqrt` from `<cmath>`

`values.size()` is `std::size_t`. Dividing a `double` by it needs `static_cast<double>(n)`
under this course's warnings. A tidy way to get min and max:
`const auto [min_it, max_it] = std::ranges::minmax_element(values);`

## ✍️ Exercises: `Lesson4.*`

- `factorial` (in the **header**): a loop with `long long result{1};`.
- `count_greater_than`: `std::ranges::count_if` and a lambda capturing `threshold`.
- `parse_double`: `trim` first. Empty means `nullopt`. Then `from_chars` and check `ec`
  **and** that everything was consumed.
- `compute_stats`: `nullopt` for empty input, otherwise fill and return a `Stats`.
- `format_stat_line`: a single `std::format` call.

```bash
cmake --build --preset debug && ./build/debug/01-modern-basics/exercises/m01_tests --gtest_filter='Lesson4.*'
```

Then all tests together:

```bash
ctest --preset debug -R Lesson
```

🎉 Once they're all green, build **csvstat v0.1**: [project/README.md](../project/README.md).
