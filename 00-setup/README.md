# Module 00: Setup & how C++ builds (Week 1)

**Goal:** a professional C++/Qt workstation, and a clear mental model of what happens between
`main.cpp` and a running program. Most beginner "mystery errors" are build errors, so this pays off fast.

## Step 1: Install the toolchain

Open a terminal (Ctrl+Alt+T) and run the following. It asks for your password.

```bash
sudo apt update
```

```bash
sudo apt install -y build-essential gdb cmake ninja-build git clang-format clang-tidy clangd valgrind libgtest-dev libgmock-dev libbenchmark-dev doxygen
```

What you just installed:

| Package | What it is |
|---|---|
| `build-essential` | GCC 15 (`g++`), the C++ compiler and linker |
| `gdb` | The debugger |
| `cmake`, `ninja-build` | Build system generator and a fast build tool. Every Qt client uses CMake now |
| `clang-format`, `clang-tidy`, `clangd` | Auto-formatter, static analyzer (finds bugs and old-style code), code intelligence |
| `valgrind` | Memory error and leak detector |
| `libgtest-dev`, `libgmock-dev` | GoogleTest and GMock, the most widely used C++ testing and mocking libraries |
| `libbenchmark-dev` | Google Benchmark, for measuring performance (Module 08) |
| `doxygen` | Generates API documentation from code comments (Module 06) |

Then install Qt 6 and Qt Creator. You'll start using Qt in week 6, but Qt Creator is your IDE from day one:

```bash
sudo apt install -y qtcreator qt6-base-dev qt6-declarative-dev qt6-tools-dev qt6-tools-dev-tools qt6-serialport-dev qt6-charts-dev qt6-graphs-dev qt6-quick3d-dev qt6-svg-dev qt6-serialbus-dev qt6-websockets-dev qt6-httpserver-dev qt6-scxml-dev qt6-l10n-tools qt6-documentation-tools qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts qml6-module-qtquick-window qml6-module-qtquick-templates qml6-module-qtqml-workerscript
```

> **Why apt and not the official Qt online installer?** The apt packages (Qt 6.10) are fully
> enough for this course, need no Qt account, and get security updates. Later, in Q9, you'll learn
> when clients need the official installer (specific Qt versions, commercial licenses, cross-compiling).

Check it worked:

```bash
g++ --version && cmake --version && qtcreator -version 2>&1 | head -1
```

## Step 2: Build the course from the terminal first

The terminal is the ground truth. IDEs just run these same commands for you.

```bash
cd ~/Desktop/C++ProWithCluade
```

```bash
cmake --preset debug
```

```bash
cmake --build --preset debug
```

```bash
./build/debug/00-setup/hello/hello
```

Then run the tests:

```bash
ctest --preset debug
```

**Many tests will FAIL. That's expected.** They are the Module 01 exercises, which you haven't done yet.
Your job in Module 01 is to turn them green.

## Step 3: Set up Qt Creator

1. Open **Qt Creator**, then **File → Open File or Project…**, and select `CMakeLists.txt` in the course folder.
2. When it asks to configure, choose the **"Debug + sanitizers"** preset. It comes from `CMakePresets.json`.
3. **Edit → Preferences → C++ → Code Style:** import or select **ClangFormat** so formatting uses the
   repo's `.clang-format`. Enable **"Format while typing"** or use **Ctrl+I** to re-indent.
4. **Edit → Preferences → Analyzer → Clang Tools:** enable **Clang-Tidy** with the
   *"Clang-Tidy and Clazy (default)"* checks. It underlines old-fashioned or risky code.
5. Useful shortcuts: **Ctrl+B** build · **Ctrl+R** run · **F5** debug · **F9** breakpoint ·
   **F10** step over · **F11** step into · **F2** go to definition · **Ctrl+K** find anything ·
   **Ctrl+Shift+R** rename symbol everywhere.
6. Tests: **Tools → Tests → Run All Tests**, or open the **Test Results** pane (Alt+8).

## Step 4: Read the lessons

1. [How a C++ program is built](lessons/01-how-cpp-builds.md)
2. [CMake essentials](lessons/02-cmake-essentials.md)
3. [Debugging and sanitizers](lessons/03-debugging-and-sanitizers.md)

## Step 5: Freelance task for week 1

See [freelance/README.md](../freelance/README.md) → *Week 1*.

## ✅ Done when

- [ ] `hello` runs and prints your compiler and C++ version
- [ ] You can explain the difference between a **compile error** and a **linker error**
- [ ] You've set a breakpoint in Qt Creator and inspected a variable
- [ ] You've watched AddressSanitizer catch a bug (lesson 3 exercise)
- [ ] You've done the [week 1 quiz](../quizzes/week-01.md)
- [ ] You've answered the [self-assessment](self-assessment.md) and pasted your answers to Claude
