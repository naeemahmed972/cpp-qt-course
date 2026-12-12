# Progress

Tick each box when it's done and reviewed with Claude.

## Phase 1: C++ foundation
- [ ] W1 · 00 Setup & how C++ builds
- [ ] W2 · 01 From C++98 to Modern C++, plus csvstat v0.1
- [ ] W3–4 · 02 OOP done properly, plus csvstat v0.2
- [ ] W5 · 03 Memory, ownership & move semantics, plus csvstat v0.3 (statcore + CLI)

## Phase 2: Qt projects
### P1 · Qt Starter apps
- [ ] W6 · QObject, signals/slots, first Widgets · lambdas, std::function, Observer
- [ ] W7 · Timers, settings, properties, Qt types · std::chrono
### P2 · DataDesk
- [ ] W8 · Main window, actions, dialogs · choosing containers, flat_map
- [ ] W9 · Model/View · algorithms, ranges and views
- [ ] W10 · SQLite, JSON, CSV · optional, variant, expected, exceptions, filesystem
- [ ] W11 · Qt Test · GoogleTest/GMock, CI on Linux and Windows, tooling
- [ ] W12 · Undo/redo, charts, translations · patterns, `<=>`, strong types · **DataDesk published**
### ★ C++ lab
- [ ] W13 · Templates, concepts, compile-time programming
### P3 · SerialScope
- [ ] W14 · ★ Concurrency lab
- [ ] W15 · QThread, QSerialPort · std::byte, `<bit>`, span, CRC
- [ ] W16 · Modbus, CAN, MQTT · variant state machines
- [ ] W17 · Custom painting, real-time plots · performance, benchmarks, mdspan
- [ ] W18 · ★ Coroutines lab · **SerialScope published**
### P4 · MachinePanel
- [ ] W19 · QML basics
- [ ] W20 · Qt Quick Controls, animations · SOLID
- [ ] W21 · QML ↔ C++ · pimpl, dependency injection
- [ ] W22 · SCXML state machines, kiosk · State pattern, secure coding
- [ ] W23 · Deployment, licensing, Raspberry Pi · ABI · **MachinePanel published**
### P5 · Legacy Rescue
- [ ] W24 · Qt 5 → 6 porting · reading and modernizing old code
- [ ] W25 · Ownership and thread fixes · C interop, portability, C++26 awareness · **case study published**

## Phase 3: Polish & launch
- [ ] W26 · csvstat / statcore v1.0 released
- [ ] W27 · Portfolio polish
- [ ] W28 · Freelance launch

## Weekly quizzes
Scores and weak spots are logged in [quizzes/README.md](quizzes/README.md).

## Notes and weak spots
(Write here what felt hard. We'll revisit these.)

### From the self-assessment (week 1)
- **Solid:** integer division, value vs reference parameters, dangling pointers, leaks and double delete, git, debugger
- **Misconception to fix:** struct vs class (in C++ the only difference is default access, *not* value vs reference as in C#)
- **To learn properly in Module 02:** what `virtual` really does, virtual destructors, constructor initializer lists, when a class needs a copy constructor (rule of 3/5/0)
- **To deepen in Module 03:** stack vs heap (lifetime, automatic cleanup), smart pointers (never used)
- **Heard of but never used:** STL containers and algorithms, `auto`, lambdas, templates. Threads are new.
- **Helps:** knows Python, so lessons can compare with Python lists, dicts and lambdas
