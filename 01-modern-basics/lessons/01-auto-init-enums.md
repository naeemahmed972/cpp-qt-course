# Lesson 01.1: `auto`, brace initialization, `nullptr`, `enum class`

## 1. Brace (uniform) initialization `{}`

C++98 had many different ways to initialize things. Modern C++ has one that works almost
everywhere: **braces**.

```cpp
int count{0};                          // a variable
double ratio{};                        // {} = zero-initialized → 0.0
std::string name{"Ada"};
std::vector<int> primes{2, 3, 5, 7};   // a list of elements
struct Point { int x; int y; };
Point p{3, 4};                         // aggregate initialization
Point origin{};                        // {0, 0}
```

Its key advantage is that **braces refuse narrowing conversions**, which silently lose data:

```cpp
double d = 3.99;
int a = d;      // compiles in C++98: a == 3, data silently lost
int b{d};       // ❌ compile ERROR: narrowing conversion from double to int
int c{static_cast<int>(d)};   // ✅ explicit and visible: "I know I'm truncating"
```

### ⚠️ The one gotcha: `std::vector` and parentheses

```cpp
std::vector<int> a{5, 1};   // 2 elements: {5, 1}           (a list)
std::vector<int> b(5, 1);   // 5 elements: {1, 1, 1, 1, 1}  (count, value)
```

If a class has a constructor that takes `std::initializer_list`, braces prefer it. Use `()`
when you mean "call the constructor with these arguments" for containers.

**Default member initializers.** Give every data member a value right in the class:

```cpp
struct Settings {
    int    retries{3};
    double timeout_s{1.5};
    bool   verbose{};        // false
};
Settings s;                  // never contains garbage
```

You'll see this in the `Stats` struct in your exercises. Uninitialized variables are one of the
most common bugs in C++98-style code.

## 2. `auto`: let the compiler write the type

```cpp
auto n = 42;                      // int
auto pi = 3.14159;                // double
auto name = std::string{"Qt"};    // std::string
auto it = my_map.find("key");     // std::map<std::string,int>::iterator, so no typing it out!
```

`auto` doesn't mean "dynamic type". The type is fixed at compile time, exactly as if you'd
written it yourself.

**When to use it**
- ✅ When the type is obvious from the right-hand side: `auto w = std::make_unique<Widget>();`
- ✅ When the type is long and unhelpful, like iterators or lambdas.
- ❌ When it hides something important. `auto x = compute();` is vague if the reader needs to know
  whether it's an `int` or a `double`.

**`auto` drops references and top-level `const`.** Add them back when you need them:

```cpp
std::vector<std::string> names{"a", "b"};
auto        first  = names[0];   // std::string: a COPY
auto&       ref    = names[0];   // std::string&: modifies the vector element
const auto& cref   = names[0];   // const std::string&: read-only, no copy  ← most common
```

## 3. `nullptr`

```cpp
void f(int);
void f(char*);
f(NULL);      // C++98: calls f(int)! NULL is just 0
f(nullptr);   // calls f(char*), as intended
```

Always use `nullptr`. Better still, from Module 03 on you'll rarely use raw pointers at all.

## 4. `enum class` (scoped enumerations)

C++98 enums leak their names into the surrounding scope and silently convert to `int`:

```cpp
enum Color { Red, Green };
enum Alert { Green, Yellow };   // ❌ error: 'Green' already defined
int x = Red + 5;                // compiles, but is nonsense
```

`enum class` fixes both problems:

```cpp
enum class Color { Red, Green, Blue };
enum class Alert { Green, Yellow, Red };   // ✅ no clash

Color c = Color::Red;                      // must qualify
// int x = c;                              // ❌ error: no implicit conversion
int raw = static_cast<int>(c);             // explicit if you really need it
```

Use `switch` to handle every value. With `-Wall`, **GCC warns if you forget a case**. That's a
huge win when someone adds a new enum value later:

```cpp
std::string_view to_string(Color c)
{
    switch (c) {
    case Color::Red:   return "red";
    case Color::Green: return "green";
    case Color::Blue:  return "blue";
    }
    return "unknown";   // unreachable, but keeps the compiler happy about a missing return
}
```

> 🧩 **Qt connection:** Qt uses `enum class` for its own scoped enums and `Q_ENUM` to make
> enums visible to QML and the debugger. You'll use this in Q1.

## 5. `using` instead of `typedef`

```cpp
typedef std::map<std::string, std::vector<double>> SeriesMap;   // C++98
using SeriesMap = std::map<std::string, std::vector<double>>;   // modern: reads left to right
```

## 6. Casts: `static_cast` and friends

C-style casts `(int)x` can do *anything*, including dangerous reinterpretations, and you can't
search for them. Modern C++ has named casts:

| Cast | Use for |
|---|---|
| `static_cast<T>(x)` | Normal conversions: `double`→`int`, `int`→`enum class`, `size_t`→`int` |
| `const_cast<T>(x)` | Removing `const`. Almost always a design smell |
| `reinterpret_cast<T>(x)` | Low-level bit reinterpretation (hardware registers, byte buffers) |
| `dynamic_cast<T>(x)` | Safe downcasting in class hierarchies (Module 02). Qt has its own `qobject_cast` |

The course's warning flags include `-Wold-style-cast`, so C-style casts show up as warnings.

## ✍️ Exercises: `Lesson1.*`

Implement `convert_temperature` and `unit_symbol` in `exercises.cpp`.
Tips: write a small helper `to_celsius(...)` and `from_celsius(...)` inside the `.cpp` file, and
use `switch` statements over the `enum class`. To keep helpers private to one `.cpp` file, put
them in an **anonymous namespace**:

```cpp
namespace {   // only visible inside this .cpp file (modern replacement for `static` functions)
double to_celsius(double value, m01::TempUnit unit) { /* ... */ }
}
```

```bash
cmake --build --preset debug && ./build/debug/01-modern-basics/exercises/m01_tests --gtest_filter='Lesson1.*'
```
