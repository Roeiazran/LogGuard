# LogGuard

A C++ command-line tool that reads a text log file, counts events by severity, and reports a simple
rule-based alert when the number of `ERROR` records reaches a configurable threshold.

LogGuard is built incrementally as a junior software-engineering learning project. The planned scope and
milestones are described in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md); per-milestone learning files are in
[docs/learning/](docs/learning/).

## Requirements

- A C++ compiler with C++20 support
- CMake 3.16 or newer

Tested on macOS 26.6.2 with Apple clang 21.0.0 and CMake 4.4.5.

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

The build output goes to the `build/` directory, which is not tracked by Git.

## Run

```bash
./build/logguard
```