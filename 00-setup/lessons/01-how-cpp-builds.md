# Lesson 00.1: How a C++ program is built

At university you probably pressed "Run" in an IDE. Professionals need to know what happens
underneath, because about half of real-world C++ problems (and many freelance bug-fix jobs) are
build problems: missing symbols, wrong include paths, duplicate definitions, mismatched libraries.

## The four stages

```
 main.cpp ─┐                                            
           ├─► 1. Preprocess ─► 2. Compile ─► main.o ─┐
 math.cpp ─┘   (#include,       (C++ → machine        ├─► 4. Link ─► program
                #define)         code, per file)       │   (joins .o files
 math.cpp ──► 1. Preprocess ─► 2. Compile ─► math.o ──┘    and libraries)
```

1. **Preprocessing:** `#include <x>` literally pastes the file's text in. `#define` does text
   substitution. The output is one big file called a **translation unit (TU)**.
2. **Compiling:** each TU is compiled **independently** into an **object file** (`.o`).
   The compiler only checks that what you *use* has been *declared*.
3. **Assembling** happens inside step 2 and you can ignore it.
4. **Linking:** the linker joins all `.o` files and libraries and connects each *use* of a
   function to its single *definition*.

### Try it by hand once

Create these three files in a scratch folder (outside the course repo):

```cpp
// math.hpp: a header holds DECLARATIONS ("this exists somewhere")
#pragma once                 // include this file at most once per TU
int square(int x);
```

```cpp
// math.cpp: a source file holds DEFINITIONS ("here is the body")
#include "math.hpp"
int square(int x) { return x * x; }
```

```cpp
// main.cpp
#include "math.hpp"
#include <iostream>
int main() { std::cout << square(7) << '\n'; }
```

```bash
g++ -std=c++23 -c math.cpp -o math.o      # compile only (-c)
g++ -std=c++23 -c main.cpp -o main.o
g++ main.o math.o -o app                  # link
./app
```

Now cause both kinds of error on purpose:

| Experiment | Error you get | Stage |
|---|---|---|
| Remove `#include "math.hpp"` from `main.cpp` | `'square' was not declared in this scope` | **Compiler** |
| Link without `math.o`: `g++ main.o -o app` | `undefined reference to 'square(int)'` | **Linker** |
| Define `square` in the header (no `inline`) and include it from 2 `.cpp` files | `multiple definition of 'square(int)'` | **Linker** |

> **Rule to remember:** *"was not declared"* means the compiler needs an `#include` or a declaration.
> *"undefined reference"* means the linker is missing a `.cpp`, `.o` or library. In Qt projects
> the second one usually means a missing `target_link_libraries(... Qt6::Something)`.

## The One Definition Rule (ODR)

- A function or global variable may be **declared** many times but **defined exactly once** in
  the whole program.
- Exceptions: `inline` functions, templates, `constexpr` functions, and classes may be *defined* in
  headers (and so in many TUs), as long as every definition is identical.
- That's why class definitions live in `.hpp` files, and non-inline function bodies live in `.cpp` files.

## Headers in Modern C++

- Use `#pragma once`. It's supported everywhere and simpler than `#ifndef` guards.
- Include **what you use**, and nothing more. Extra includes slow down builds. Big Qt projects can
  take 20+ minutes to build, and clients notice.
- Prefer a **forward declaration** (`class Foo;`) in a header when you only use `Foo&` or `Foo*`.
- **Never** put `using namespace std;` in a header. It leaks into every file that includes it.
  (In `.cpp` files, professionals also mostly avoid it. You'll write `std::` everywhere in this course.)

## What `-std=c++23` and `-O2` mean

| Flag | Meaning |
|---|---|
| `-std=c++23` | Language version. You studied C++98; we skip 03/11/14/17/20 straight to 23 |
| `-O0` / `-O2` | No optimization (debuggable) / optimized (release) |
| `-g` | Include debug info for gdb |
| `-Wall -Wextra` | Turn on warnings. **Professionals build with zero warnings** |
| `-fsanitize=address` | Add runtime checks for memory bugs (lesson 3) |

CMake sets all of these for you, which is the next lesson.

## ✍️ Check yourself

1. Why can `main.cpp` compile successfully even though `square` has no body in it?
2. You get `undefined reference to 'QWidget::show()'`. Which stage failed, and what's the likely fix?
3. Why do templates usually live entirely in headers?

(Answers: bring them to the Module 00 review.)
