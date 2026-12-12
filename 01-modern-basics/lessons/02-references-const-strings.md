# Lesson 01.2: References, const-correctness, strings and `string_view`

This lesson is about **how data moves into and out of functions**. Getting it right is the
difference between code that's correct and fast and code that's slow or subtly broken.

## 1. Values, references and pointers

```cpp
void by_value(std::string s);          // gets its own COPY. Caller's string is safe, but copying costs
void by_ref(std::string& s);           // works on the caller's string. Can MODIFY it
void by_cref(const std::string& s);    // works on the caller's string, read-only, no copy
void by_ptr(std::string* s);           // like a reference, but can be nullptr ("optional")
```

A **reference** is an alias, another name for an existing object. It must be initialized,
can never be null, and can never be re-pointed:

```cpp
int a{1}, b{2};
int& r = a;   // r IS a
r = b;        // copies b's VALUE into a (now a == 2). It does NOT make r refer to b
```

### Professional parameter-passing rules

| You want to… | Parameter type | Example |
|---|---|---|
| Read a small, cheap type (`int`, `double`, `bool`, enums, small structs) | **by value** | `double area(double r)` |
| Read a big type (`std::vector`, `std::string`, classes) | **`const T&`** | `double sum(const std::vector<double>& v)` |
| Read text | **`std::string_view`** (by value) | `std::size_t count_words(std::string_view s)` |
| Modify the caller's object | **`T&`** | `void to_upper_in_place(std::string& s)` |
| Take ownership (store it inside an object) | **by value, then `std::move`** | Module 03 |
| "Maybe there's an object" | `T*` or `std::optional<T>` | |

**Return values:** just return by value: `std::vector<int> make()`. Modern compilers don't
copy return values (*copy elision* and *move semantics*, Module 03). The C++98 habit of
`void make(std::vector<int>& out)` is no longer needed.

## 2. `const`-correctness

`const` is a promise checked by the compiler: *"this won't be modified."*

```cpp
const int max_users{100};                 // a constant
void print(const std::vector<int>& v);    // print() promises not to change v

class Account {
public:
    double balance() const { return balance_; }   // const MEMBER function: doesn't modify *this
    void deposit(double amount) { balance_ += amount; }
private:
    double balance_{};
};

const Account acc;
acc.balance();     // ✅ allowed
// acc.deposit(5); // ❌ error: deposit() isn't const
```

**Rule:** make everything `const` unless it needs to change. Local variables included:

```cpp
const auto total = price * quantity;   // the reader knows instantly that this never changes
```

Clients and code reviewers look for this, and Qt's own API is carefully const-correct.

## 3. `std::string` essentials you may have missed

```cpp
std::string s{"Hello, World"};
s.size();                     // 12
s.empty();                    // false
s.substr(7, 5);               // "World" (a NEW string, which allocates)
s.find("World");              // 7, or std::string::npos if not found
s.starts_with("Hell");        // C++20 ✅
s.ends_with("ld");            // C++20 ✅
s.contains("lo, W");          // C++23 ✅
s += "!";                     // append
std::to_string(3.5);          // "3.500000"
```

Character functions from `<cctype>` have a classic trap: they take an `int` that must be
representable as `unsigned char`. Plain `char` can be negative (for example, bytes of UTF-8 text
like `°`), which is **undefined behavior**:

```cpp
char c = text[i];
std::toupper(c);                                  // ❌ UB for negative chars
std::toupper(static_cast<unsigned char>(c));      // ✅ correct
```

`toupper` returns an `int`. With this course's warnings you'll need
`static_cast<char>(...)` to put it back into a `char`, which is good because it makes the
conversion visible.

## 4. `std::string_view`: read-only text without copying (C++17)

A `string_view` is just **a pointer and a length** that looks at characters someone else owns.

```cpp
std::size_t count_vowels(std::string_view text);   // one function accepts all of these:

count_vowels("literal");                 // const char*: no std::string created
count_vowels(std::string{"owned"});      // std::string
count_vowels(some_view.substr(0, 3));    // substr on a view is FREE: no allocation
```

Compare `const std::string&`: passing `"literal"` **creates a temporary std::string**
(which allocates) every call.

### ⚠️ The danger: a view doesn't own anything

```cpp
std::string_view dangerous()
{
    std::string local{"temporary"};
    return local;          // ❌ returns a view of a string that's destroyed right here
}                          //    the caller reads freed memory. ASan will catch it

std::string_view v = std::string{"temp"} + "orary";   // ❌ the temporary dies at the ';'
```

**Rules for `string_view`:**
- ✅ Great as a **function parameter** for reading text.
- ✅ OK to **return** if it points into something the *caller* owns (like `trim()` in your
  exercises, which returns part of its input).
- ❌ Don't store it in a class member or keep it longer than the string it views, unless
  you're sure about lifetimes.
- ❌ A `string_view` is **not null-terminated**, so don't pass `.data()` to C functions expecting `const char*`.

### Useful `string_view` operations

```cpp
std::string_view sv{"  key = value  "};
sv.find_first_not_of(" \t");       // index of first non-space, or npos
sv.find_last_not_of(" \t");
sv.remove_prefix(2);               // shrink the view from the front (no copying)
sv.remove_suffix(2);
sv.substr(pos, count);             // a smaller view
std::string owned{sv};             // make an owning copy when you need one
```

> 🧩 **Qt connection:** Qt has the same idea: `QString` owns text and `QStringView`/`QAnyStringView`
> view it. Same lifetime rules.

## ✍️ Exercises: `Lesson2.*`

- `to_upper_in_place`: loop with `for (char& c : text)` (note the `&`!) and use the `unsigned char` cast.
- `trim`: use `find_first_not_of` / `find_last_not_of`. Watch out for the all-whitespace case
  (`npos`!). The test `TrimReturnsViewIntoOriginal` checks you don't copy.
- `count_words`: walk the characters and count each time you move from whitespace to
  non-whitespace (`std::isspace`, with the cast).

```bash
cmake --build --preset debug && ./build/debug/01-modern-basics/exercises/m01_tests --gtest_filter='Lesson2.*'
```
