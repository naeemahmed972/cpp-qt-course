# Lesson 00.3: Debugging and sanitizers

C++ lets you write code that compiles cleanly, runs "fine" on your machine, and then crashes on
the client's. The reason is **undefined behavior (UB)**: reading out of bounds, using freed
memory, signed integer overflow, data races. Professionals don't guess about UB. They use tools.

## 1. Sanitizers: your first line of defence

The `debug` preset compiles with `-fsanitize=address,undefined`:

- **AddressSanitizer (ASan)** catches out-of-bounds reads and writes, use-after-free,
  double free and memory leaks.
- **UndefinedBehaviorSanitizer (UBSan)** catches signed overflow, invalid shifts, null
  dereferences, misaligned access and more.

They make the program about 2× slower, which is fine during development, and they report **the
exact line**.

### Exercise: catch the bugs in `buggy.cpp`

```bash
cmake --build --preset debug && ./build/debug/00-setup/hello/buggy
```

1. Read the ASan report from the top. Find the line `#0 ... buggy.cpp:NN`. That's where the bad
   access happened. Words like *heap-buffer-overflow* and *READ of size 4* tell you what kind
   of bug it is.
2. Fix the loop bug and run again. Now UBSan reports *signed integer overflow*.
3. Fix that too, then explain both bugs in your own words in the Module 00 review.

> **Bonus fact:** if `sum_first_n` used `values[i]` instead of a raw pointer, you'd get a different
> message first: `Assertion '__n < this->size()' failed`. Ubuntu's GCC turns on **standard-library
> assertions** (`_GLIBCXX_ASSERTIONS`) by default, so `std::vector::operator[]` checks bounds.
> Other compilers and distributions often don't, so don't rely on it: that's what sanitizers are for.

> Note that `buggy` doesn't use `course_warnings()`. With warnings on, the compiler might
> have flagged part of the problem itself. That's a lesson too: **warnings plus sanitizers
> together** catch most beginner bugs before any client sees them.

## 2. The debugger (gdb, through Qt Creator)

1. Open `00-setup/hello/main.cpp` in Qt Creator.
2. Choose the `hello` target as the run target (the computer icon at the bottom left).
3. Click in the margin next to a line to set a breakpoint (**F9**), then press **F5** to debug.
4. Use **F10** to step over, **F11** to step into, and **Shift+F11** to step out.
5. The **Locals** pane shows variable values. Hover over a variable to see it too.
   Qt Creator shows `std::string`, `std::vector` and later `QString` nicely.

### From the terminal (worth knowing for remote and embedded boards)

```bash
gdb ./build/debug/00-setup/hello/hello
(gdb) break main
(gdb) run
(gdb) next          # step over
(gdb) print name
(gdb) bt            # backtrace: how did we get here? (essential for crashes)
(gdb) quit
```

## 3. Valgrind (for when you can't recompile)

ASan needs recompiling. Valgrind runs any existing binary, slowly but thoroughly. It's useful
when a client sends you a program that crashes:

```bash
cmake --build --preset release && valgrind ./build/release/00-setup/hello/hello
```

(Don't combine Valgrind with ASan builds. Use the release build.)

## The professional habit

1. Develop in **Debug + sanitizers** with **zero warnings**.
2. When something crashes, get a **backtrace** first (`bt`), then think.
3. Before delivering to a client, run the tests in **both** debug and release.
