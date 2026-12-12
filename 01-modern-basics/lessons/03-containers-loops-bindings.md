# Lesson 01.3: Containers, range-for, structured bindings

Professional C++ code almost never uses raw arrays or `new[]`. It uses **standard containers**.
This lesson covers the three you'll use most. Module 04 goes deep into the rest.

## 1. `std::vector<T>`: your default container

A dynamic array: contiguous memory, fast to iterate, grows automatically.

```cpp
std::vector<double> readings;          // empty
readings.push_back(21.5);              // add to the end
readings.emplace_back(22.0);           // construct in place (Module 03 explains the difference)
readings.reserve(1000);                // pre-allocate when you know roughly how many
readings.size();                       // number of elements (type: std::size_t, UNSIGNED)
readings.empty();                      // prefer this over size() == 0
readings.front(); readings.back();
readings[0];                           // no bounds check: fast, but UB if out of range
readings.at(0);                        // bounds-checked: throws std::out_of_range
readings.clear();
```

> **"When in doubt, use `std::vector`"** is the standard advice from C++'s creator and from
> every major style guide. Its cache-friendly layout often beats `std::list` even for inserting in the middle.

## 2. `std::array<T, N>`: a fixed-size array that behaves

```cpp
int old_style[3] = {1, 2, 3};          // C array: decays to a pointer, doesn't know its size
std::array<int, 3> modern{1, 2, 3};    // knows its size, can be copied, compared, returned
modern.size();                         // 3
```

## 3. `std::map<K, V>`: sorted key → value lookup

```cpp
std::map<std::string, int> stock{{"apples", 5}, {"pears", 2}};

stock["kiwis"] = 7;          // insert or overwrite
stock["apples"] += 1;        // operator[] creates the key with value 0 if missing. Handy for counting!
stock.contains("pears");     // C++20 ✅ (C++98 needed stock.find(k) != stock.end())

if (auto it = stock.find("pears"); it != stock.end()) {   // if-with-initializer (C++17)
    std::println("pears: {}", it->second);
}
```

A `map` keeps keys **sorted**. Iterating it visits keys in order, alphabetical for strings.
`std::unordered_map` is a hash table: usually faster lookups, but no ordering.

⚠️ `operator[]` **inserts** missing keys, so you can't use it on a `const std::map`. Use
`.at(key)` (throws if missing) or `.find(key)` there instead.

## 4. Range-based `for`

```cpp
std::vector<std::string> names{"Ada", "Bjarne", "Herb"};

for (const auto& name : names) { /* read */ }      // ← default choice: no copy, read-only
for (auto& name : names) { name += "!"; }          // modify the elements
for (auto name : names) { /* ... */ }              // copies each string. Usually a mistake for big types
for (int n : {1, 2, 3}) { /* ... */ }              // copying small types like int is fine
```

### Why the index loop gives you warnings

```cpp
for (int i = 0; i < names.size(); ++i)   // ⚠️ -Wsign-compare: int vs std::size_t (unsigned)
```

Prefer range-for. If you really need the index, use `std::size_t i`. In C++23 you can also write
`for (auto [i, name] : std::views::enumerate(names))` (Module 04).

### Never modify a container's size while looping over it

```cpp
for (auto& x : v) {
    if (x == 0) v.push_back(1);   // ❌ may reallocate, so x and the loop are now dangling. UB
}
```

## 5. Structured bindings (C++17)

Unpack a `pair`, `tuple`, `struct` or `std::array` into named variables:

```cpp
std::pair<std::string, int> best{"kiwi", 5};
auto [word, count] = best;                 // word == "kiwi", count == 5

struct Point { double x; double y; };
const auto [x, y] = Point{1.5, 2.5};

std::map<std::string, int> freq{{"a", 1}, {"b", 2}};
for (const auto& [key, value] : freq) {    // ← extremely common. Compare it.first / it->second
    std::println("{} = {}", key, value);
}
```

## 6. A first look at algorithms

`<algorithm>` has well-tested building blocks. Use them instead of hand-written loops when one fits:

```cpp
std::vector<int> v{5, 3, 9, 1};
std::ranges::sort(v);                                   // C++20 ranges version: pass the whole container
auto it = std::ranges::find(v, 9);                      // iterator to 9, or v.end()
bool any_big = std::ranges::any_of(v, [](int n) { return n > 8; });   // lambda: next lesson
auto [min_it, max_it] = std::ranges::minmax_element(v);
```

Module 04 covers algorithms properly. For now, know that they exist.

## ✍️ Exercises: `Lesson3.*`

- `keep_even`: create a result vector, loop with range-for, `push_back` the evens.
  (Bonus after Lesson 4: do it with `std::ranges::copy_if` and a lambda.)
- `word_frequencies`: walk the text and build each word in a `std::string current`, lower-cased
  with `std::tolower` (with the `unsigned char` cast). When you hit a non-letter, do
  `++freq[current]` if `current` isn't empty, then clear it. Don't forget the last word!
- `most_frequent_word`: range-for with structured bindings. Because the map is sorted, using
  `count > best_count` (strictly greater) makes ties go to the alphabetically first word automatically.

```bash
cmake --build --preset debug && ./build/debug/01-modern-basics/exercises/m01_tests --gtest_filter='Lesson3.*'
```
