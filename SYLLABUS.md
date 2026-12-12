# Syllabus: Professional C++ & Qt, learned together through projects

**Pace:** 10–20 hours/week · **Length:** about 28 weeks (7 months)
**Toolchain:** Ubuntu 26.04 · GCC 15 · CMake 4 · Ninja · Qt 6.10 · Qt Creator 18 · GoogleTest/GMock
**Language standard:** C++23, with C++20 as the core. C++26 is covered as awareness only.

Each week is roughly: **40% reading and examples, 45% exercises and projects, 10% freelance profile work, 5% review quiz.**

Legend: 🟢 used daily in professional work · 🟡 good to know, comes up regularly · ⚪ awareness only: recognize it and explain it to a client

## How the course is shaped

```
Phase 1 · C++ foundation (weeks 1–5)
   └─ the C++ that Qt assumes you already know: modern syntax, OOP, RAII, ownership, move

Phase 2 · Learn by building Qt projects (weeks 6–25)
   ├─ P1  Qt Starter apps   (weeks 6–7)
   ├─ P2  DataDesk          (weeks 8–12)   desktop Widgets app
   ├─ ★   C++ lab: templates & concepts (week 13)
   ├─ P3  SerialScope       (weeks 14–18)  device monitor + live plots (includes concurrency and coroutine labs)
   ├─ P4  MachinePanel      (weeks 19–23)  QML touch HMI
   └─ P5  Legacy Rescue     (weeks 24–25)  modernize an old Qt 5 / C++98 app

Phase 3 · Polish & launch (weeks 26–28)
```

Every Qt week has two parts: the **Qt you learn** and the **C++ taught inside it**. When a C++ topic is
too big to learn inside a project, it gets a short **★ C++ lab** week, and the project then uses it right away.

**One core library through the whole course: `statcore`.** The `csvstat` work you start in Module 01
grows into a **pure C++ library with no Qt dependency** (statistics, parsing, data handling) plus a
command-line tool. DataDesk and SerialScope use it as their engine. Keeping a plain C++ core
separate from a Qt interface is how professional apps are built, and it shows clients you understand architecture.

---

## Phase 1: C++ foundation (weeks 1–5)

### Week 1 · Module 00: Setup & how C++ builds
- 🟢 Compile → link, translation units, headers, the One Definition Rule
- 🟢 CMake targets, `PUBLIC`/`PRIVATE`, presets, out-of-source builds
- 🟢 gdb in Qt Creator, AddressSanitizer and UBSan, Valgrind
- 🟢 Git for professionals: commits that tell a story, branches, `.gitignore`, pull requests

### Week 2 · Module 01: From C++98 to Modern C++ → *csvstat v0.1*
- 🟢 `auto`, brace initialization, `nullptr`, `enum class`, `using` aliases, named casts
- 🟢 References, `const`-correctness, parameter-passing rules, `std::string_view`
- 🟢 `vector`/`array`/`map`, range-for, structured bindings, `if`-with-initializer
- 🟢 `constexpr`, lambdas (intro), `std::optional`, `std::from_chars`, `std::format`/`std::print`

### Weeks 3–4 · Module 02: OOP done properly → *csvstat v0.2*
- 🟢 Classes and invariants, constructors, member initializer lists, `explicit`, default member initializers
- 🟢 **RAII**: resources tied to object lifetime (the most important C++ idea)
- 🟢 Rule of 0 / 3 / 5, `= default`, `= delete`
- 🟢 Encapsulation, `static` members, `friend` (and why it's rare)
- 🟢 Inheritance vs composition, `virtual`, abstract interfaces, `override`/`final`, virtual destructors
- 🟢 Operator overloading, **three-way comparison `<=>`** and defaulted `operator==` (C++20)
- 🟡 **Designated initializers** `Config{.port = 8080, .verbose = true}` (C++20)
- 🟡 Object slicing, `dynamic_cast`, and why deep hierarchies are a design smell

### Week 5 · Module 03: Memory, ownership & move semantics → *csvstat v0.3, split into `statcore` + CLI*
- 🟢 Stack vs heap, object lifetime, dangling references
- 🟢 `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`, `make_unique`/`make_shared`
- 🟢 Value categories, rvalue references, move constructor and move assignment, `noexcept` moves
- 🟢 `std::move`, copy elision and RVO, "pass by value and move" for sinks
- 🟡 Perfect forwarding, `std::forward`, `emplace_back`, custom deleters, `std::exchange`
- 🟢 Splitting a project into a library and an app (sets up `statcore`)

> Why these four first: Qt creates objects with `new` and lets **parents** delete them, passes data with
> **implicit sharing**, and is designed around **classes and virtual functions**. Without RAII and ownership,
> Qt code looks like "just use `new`". With them, you understand *why* Qt works the way it does.

---

## Phase 2: Learn by building Qt projects (weeks 6–25)

### P1 · Qt Starter apps (weeks 6–7)
Two small apps to learn the Qt basics fast: a **unit converter** (reusing your Module 01
temperature code) and a **focus timer** with settings and notifications.

| Week | Qt you learn | C++ taught inside it |
|---|---|---|
| 6 | 🟢 `QObject`, `moc`, signals and slots, the event loop, **parent/child ownership** (compared with `unique_ptr`), Qt + CMake, first Widgets and layouts, Qt Designer | 🟢 Lambdas in depth: captures, `[this]`, lifetime dangers · 🟢 `std::function` and callbacks · 🟢 Observer pattern · 🟡 `<numbers>` |
| 7 | 🟢 `QTimer`, `QSettings`, `Q_PROPERTY`, `Q_ENUM`, `qobject_cast`, `QString`/`QList`/`QVariant` and **implicit sharing**, `qDebug` and logging categories, resources (`.qrc`) | 🟢 `std::chrono` durations and clocks · 🟢 `enum class` in real APIs · 🟢 Qt containers vs std containers: when to use which |

### P2 · DataDesk: a desktop data app (weeks 8–12) · portfolio #2
A real business-style app: import CSV, edit data in tables, filter and sort, store it in SQLite,
show statistics (from `statcore`) and charts, undo and redo, translations.

| Week | Qt you learn | C++ taught inside it |
|---|---|---|
| 8 | 🟢 `QMainWindow`, actions, menus, toolbars, docks, dialogs, status bar | 🟢 Choosing containers, iterator invalidation · 🟡 `std::flat_map`/`flat_set` (C++23) |
| 9 | 🟢 **Model/View**: `QAbstractTableModel`, roles, delegates, `QSortFilterProxyModel`, large datasets | 🟢 Algorithms, **ranges and views** (`filter`, `transform`, `zip`, `enumerate`, `chunk`, `ranges::to`) · 🟢 generic lambdas |
| 10 | 🟢 `QSqlDatabase` + SQLite, JSON (`QJsonDocument`), CSV import/export, `QFileDialog` | 🟢 `std::optional`, **`std::variant`** + `std::visit`, **`std::expected`** · 🟢 exceptions vs error codes, exception safety · 🟢 `std::filesystem` |
| 11 | 🟢 **Qt Test** for the GUI, project structure for real apps | 🟢 **GoogleTest + GMock** for `statcore` · 🟢 **GitHub Actions CI on Linux and Windows (MSVC)** · 🟡 vcpkg, `FetchContent` · 🟢 `clang-tidy` · 🟡 Doxygen · ⚪ C++20 Modules and `import std;` |
| 12 | 🟢 **Undo/redo** (`QUndoStack`), charts, style sheets, high-DPI and dark mode, **translations** (`tr()`, `lupdate`), accessibility basics · **publish DataDesk** | 🟢 Command and Strategy patterns · 🟢 `<=>` for sortable records · 🟢 Strong types |

### ★ Week 13 · C++ lab: templates & compile-time programming → *statcore becomes generic*
- 🟢 Function and class templates, type deduction, CTAD
- 🟢 **Concepts** and `requires` (C++20), standard concepts, writing your own, abbreviated templates
- 🟡 Variadic templates, fold expressions, `if constexpr`, type traits
- 🟡 **`consteval`, `constinit`**, `if consteval`, compile-time lookup tables
- 🟡 **Deducing `this`** (C++23), CRTP, reading template errors without panic
- 🟡 Qt link: why a `Q_OBJECT` class can't be a template, and the patterns Qt uses instead

### P3 · SerialScope: device monitor with live plots (weeks 14–18) · portfolio #3
Connect to a serial or Modbus device (a **simulated device** is included, so no hardware is needed), decode its
data, plot it live at high rates, log to file, and analyze it with `statcore`.

| Week | Qt you learn | C++ taught inside it |
|---|---|---|
| ★ 14 | *C++ lab: concurrency* (`statcore` gets parallel processing) | 🟢 `std::jthread`, **`std::stop_token`** · 🟢 mutexes, `scoped_lock`, deadlocks · 🟢 `condition_variable`, a thread-safe queue · 🟢 `async`/`future` · 🟡 atomics and the memory model basics · 🟡 **`latch`, `barrier`, `counting_semaphore`** · 🟢 ThreadSanitizer · ⚪ parallel algorithms, C++26 `std::execution` |
| 15 | 🟢 `QThread` + worker objects, `QtConcurrent`, `QFuture`, cross-thread signals · 🟢 **`QSerialPort`** | 🟢 **`std::byte`, `<bit>`** (`bit_cast`, `byteswap`, `endian`), **`std::span`** · 🟢 protocol framing, checksums, `constexpr` CRC tables · 🟡 `<random>` for the simulator |
| 16 | 🟢 **Modbus RTU/TCP and CAN bus** (Qt Serial Bus) · 🟡 **MQTT** (Eclipse Paho) | 🟢 State machines with `std::variant` · 🟢 timeouts and retries with `std::chrono` |
| 17 | 🟢 `QPainter` custom widgets, mouse and keyboard events, **real-time plots** (Qt Graphs), data decimation · 🟡 the Graphics View framework | 🟢 **Performance**: cache-friendliness, ring buffers, avoiding allocations · 🟢 **Google Benchmark**, `perf`, flame graphs · 🟡 **`std::mdspan`** (C++23) for 2-D data and heatmaps |
| ★ 18 | *C++ lab: coroutines* · **publish SerialScope** | 🟡 Coroutines: `co_yield`, `co_await`, `co_return`, **`std::generator`** (C++23) for lazy file reading in `statcore` · 🟡 coroutines vs threads vs callbacks · ⚪ QCoro (coroutines in Qt), Asio |

### P4 · MachinePanel: a QML touch HMI (weeks 19–23) · portfolio #4
An industrial machine control panel: gauges, live values, alarms, operating modes, a settings screen, and a
C++ backend that talks to the SerialScope simulator. Deployable to a Raspberry Pi.

| Week | Qt you learn | C++ taught inside it |
|---|---|---|
| 19 | 🟢 QML syntax, **property bindings**, Qt Quick basics, layouts, JavaScript in QML (and when to avoid it) | 🟡 `std::source_location`, `std::stacktrace` (C++23) for diagnostics and logging |
| 20 | 🟢 Qt Quick Controls, `ListView` and delegates, states, transitions, animations, touch input, custom styles | 🟢 Design principles: SOLID, value semantics |
| 21 | 🟢 **QML ↔ C++**: `QML_ELEMENT`, `qt_add_qml_module`, `Q_INVOKABLE`, singletons, exposing C++ models · 🟢 HMI architecture (backend/frontend) | 🟢 **Pimpl / d-pointer** (how Qt itself keeps binary compatibility) · 🟡 dependency injection for testability, type erasure |
| 22 | 🟡 State machines with **Qt SCXML** (machine modes, alarms), virtual keyboard, kiosk mode, QML profiling and `qmllint` | 🟢 The State pattern · 🟢 secure coding basics: validating untrusted input |
| 23 | 🟢 **Deployment**: AppImage, `.deb`, `windeployqt`, the CMake deployment API · 🟢 **Qt licensing** (LGPL vs commercial, GPL-only modules) · 🟡 **cross-compiling for Raspberry Pi**, `eglfs`, Yocto/Boot2Qt awareness · ⚪ WebAssembly, Android · **publish MachinePanel** | 🟡 Shared libraries, symbol visibility, ABI, and why it breaks |

### P5 · Legacy Rescue (weeks 24–25) · portfolio #5 (before/after case study)
You get a deliberately old-fashioned **Qt 5 + C++98** app full of raw `new`/`delete`, old-style
`connect(SIGNAL(...))` and bugs, and modernize it into Qt 6 + C++23. This is a very common paid freelance job.

| Week | Qt you learn | C++ taught inside it |
|---|---|---|
| 24 | 🟢 **Qt 5 → Qt 6 porting**: removed and changed APIs, `qmake` → CMake, string-based → function-pointer `connect` | 🟢 Reading a large unknown codebase · 🟢 characterization tests before changing anything · 🟢 `clang-tidy` `modernize-*` fixes |
| 25 | 🟢 Fixing threading and ownership bugs in old Qt code · writing a client-style change report | 🟢 Calling C libraries (`extern "C"`, RAII wrappers) · 🟢 portability (MSVC vs GCC, paths, `char` signedness, endianness) · ⚪ pybind11 for Python bindings · ⚪ **C++26 awareness**: reflection, contracts, `std::execution`, `inplace_vector` |

---

## Phase 3: Polish & launch (weeks 26–28)

| Week | Focus |
|---|---|
| 26 | **csvstat / statcore v1.0**: final API cleanup, documentation, benchmarks, CI badges, GitHub release |
| 27 | Polish all portfolio projects: READMEs, screenshots or GIFs, release builds for Linux and Windows |
| 28 | **Freelance launch**: profiles finalized, mock technical interview, first proposals sent, course retrospective |

---

## Portfolio

| # | Project | Niche | Ready by |
|---|---|---|---|
| 1 | **csvstat + statcore:** a tested, generic, multi-threaded C++ statistics library and CLI with Linux/Windows CI | Scientific / data | Grows all course, v1.0 in week 26 |
| 2 | **DataDesk:** a desktop data app (SQLite, Model/View, filtering, import/export, charts, undo, translations) | Desktop Widgets | Week 12 |
| 3 | **SerialScope:** a serial and Modbus device monitor with live plotting and data logging | Scientific + industrial | Week 18 |
| 4 | **MachinePanel:** a QML touch HMI with a C++ backend and a state machine, deployable to Raspberry Pi | Embedded / HMI | Week 23 |
| 5 | **Legacy Rescue:** a before/after case study of a Qt 5 + C++98 app modernized to Qt 6 + C++23 | Maintenance and porting | Week 25 |

---

## Freelance track (runs in parallel; details in [freelance/README.md](freelance/README.md))

| Week | Milestone |
|---|---|
| 1 | GitHub cleaned up; course repo pushed |
| 2 | Market research: 15 real Qt/C++ job posts analysed |
| 4 | GitHub profile README |
| 7 | LinkedIn profile; first post showing your Qt starter apps |
| 9 | **Freelancing business basics**: platform fees, getting paid internationally, taxes in your country, milestone contracts |
| 11 | CI badges on your repos |
| 12 | DataDesk published, so **Upwork/Freelancer profile drafted** with your first real portfolio item |
| 13 | **Client skills**: estimating hours, writing proposals, clarifying questions, handling scope creep |
| 14 | **Start applying** for small jobs (bug fixes, small Qt tools, small ports) |
| 18 | Portfolio page; **technical interview practice** |
| 24 | Rate review and repeat-client strategy |
| 28 | 5 portfolio pieces live; target: first 3–5 paid jobs and reviews |

---

## How each week works

1. Read that week's lessons and type the examples yourself. Don't copy and paste.
2. Do the exercises. Each has **tests that fail until you implement it correctly**: GoogleTest
   for C++ code, Qt Test for Qt code.
3. Build that week's part of the project.
4. Tell Claude **"Week NN done"**: we review your code together, and then the next week is written,
   tuned to how you did.
5. Take the **weekly review quiz** in [quizzes/](quizzes/README.md). It's 15–20 minutes, mixes this week's topics with your
   earlier weak spots (spaced repetition), and Claude marks it.
6. Tick the week in [PROGRESS.md](PROGRESS.md).
