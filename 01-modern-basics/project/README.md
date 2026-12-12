# csvstat v0.1 (portfolio project #1, step 1 of 9)

`csvstat` is a command-line data tool. From week 5 its logic moves into **`statcore`**, a pure
C++ library (no Qt) that the Qt apps DataDesk and SerialScope use as their engine.

| Version | Week | Feature |
|---|---|---|
| **v0.1** | **2** | One column of numbers, then count/min/max/mean/stddev |
| v0.2 | 3–4 | `Column` and `Report` classes, clean OOP design, comparable types with `<=>` |
| v0.3 | 5 | Split into the `statcore` library and the `csvstat` app; efficient loading with move semantics |
| v0.4 | 9–10 | Multiple columns with headers, median/percentiles, ranges pipelines, `std::expected` errors (used by DataDesk) |
| v0.5 | 11 | Full GoogleTest suite, CI on Linux and Windows |
| v0.6 | 13 | Generic statistics over any numeric type, constrained with concepts |
| v0.7 | 14 | Multi-threaded processing of large files with cancellation |
| v0.8 | 17–18 | Benchmarks, and lazy line reading with a `std::generator` coroutine (used by SerialScope logs) |
| **v1.0** | 26 | Final API, docs, GitHub release |

Scientific and industrial clients deal with CSV data constantly, so this is a very relevant portfolio piece.

## v0.1 specification

```bash
./build/debug/01-modern-basics/project/csvstat 01-modern-basics/project/data/temperatures.csv
```

Exact expected output:

```
values: 8 (skipped 1 invalid line)
min           18.600
max           24.900
mean          21.625
stddev         1.877
```

Rules:
- Empty or whitespace-only lines are ignored silently.
- A non-empty line that isn't a number counts as *skipped*. Write `line` vs `lines` correctly
  (1 line, 2 lines).
- Errors go to **stderr** with exit code **1**: wrong argument count, file can't be opened, no numeric data.
- Do the work by calling `m01::parse_double`, `m01::trim`, `m01::compute_stats` and
  `m01::format_stat_line`. Don't duplicate their logic.

Test the error cases too:

```bash
./build/debug/01-modern-basics/project/csvstat does-not-exist.csv; echo "exit code: $?"
```
