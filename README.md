# C++ Pro With Claude

A self-paced course that takes you from **university-level C++98** to **professional Modern C++ (C++20/23)**
and **Qt 6 (Widgets + QML)**. After a 5-week C++ foundation, you learn both together by building real Qt
projects, which become your freelance portfolio.

- 📚 Full roadmap: [SYLLABUS.md](SYLLABUS.md)
- ✅ Your progress: [PROGRESS.md](PROGRESS.md)
- 📝 Weekly review quizzes: [quizzes/README.md](quizzes/README.md)
- 💼 Freelance profile work: [freelance/README.md](freelance/README.md)
- 🚀 **Start here:** [00-setup/README.md](00-setup/README.md)

## Repository layout

```
00-setup/            Week 1: toolchain, how C++ builds, CMake, debugging
01-modern-basics/    Week 2: from C++98 to Modern C++
  lessons/           read these in order
  exercises/         implement the TODOs until all tests pass
  project/           this module's step of the csvstat portfolio project
quizzes/             weekly review quizzes and score log
cmake/               shared CMake helpers (compiler warnings)
freelance/           profile, portfolio and proposal work
CMakeLists.txt       one top-level project: open it in Qt Creator
CMakePresets.json    debug (with sanitizers) and release builds
```

Project folders (`p1-qt-starter/`, `p2-datadesk/`, …) are added week by week as you progress, so the course follows your actual progress.

## Daily commands

```bash
cmake --preset debug          # configure (once, or after editing CMakeLists.txt)
cmake --build --preset debug  # compile everything
ctest --preset debug          # run all tests
```
