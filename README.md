# LogGuard

A C++ command-line tool that reads a text log file, counts events by severity, and reports a simple
rule-based alert when the number of `ERROR` records reaches a configurable threshold.

LogGuard is built incrementally as a junior software-engineering learning project. The planned scope and
milestones are described in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md); per-milestone learning files are in
[docs/learning/](docs/learning/), and engineering decisions are recorded in [docs/adr/](docs/adr/).

**Version:** 0.1.0 (first release: the command-line MVP).

## Features

- Reads one log file line by line; only counters are kept in memory, not the file's lines or records.
- Parses records of the form `<timestamp> <severity> <message>`:
  - the timestamp is a single token, treated as text;
  - the severity is `INFO`, `WARN` or `ERROR`;
  - the message is non-empty and may contain spaces.
- Counts and skips malformed lines (blank lines, unknown severities, missing fields) instead of stopping.
- Prints a summary: total, valid and malformed lines, a count per severity, and the alert result.
- Raises an alert when the `ERROR` count reaches the threshold (default 2, or a positive integer argument).
- Reports invalid usage and file errors on standard error with a nonzero exit code.

## Requirements

- A C++ compiler with C++20 support
- CMake 3.20 or newer (the project needs 3.16; `ctest --test-dir` below needs 3.20)

Tested on macOS 26.6.2 (arm64) with AppleClang 12.0.5 and CMake 4.4.5, and on Ubuntu 24.04 (AArch64) with GCC
13.3.0 and CMake 3.28.3 (see [Linux development environment](#linux-development-environment)).

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

The build output goes to the `build/` directory, which is not tracked by Git.

To choose a build type, add it when configuring:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug     # debug symbols (-g)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release   # optimized, defines NDEBUG
cmake --build build
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

The suite has 16 tests and passes in both Debug and Release builds:

- **Unit tests** (`ParserTest`, `AnalyzerTest`, `CliTest`): record parsing and malformed cases, counting and
  alert boundaries, threshold parsing and validation.
- **Command-line tests** (`Cli*`): run `logguard` with valid and invalid arguments and check exit codes and the
  alert line.
- **End-to-end test** (`EndToEndSample`): runs `logguard` on [sample.log](sample.log) and compares its whole output
  with [tests/expected/sample.out](tests/expected/sample.out).

The tests use a small framework-free `check` helper instead of `assert`, so they also detect failures in Release
builds, where `NDEBUG` disables `assert`.

## Usage

```bash
./build/logguard <log-file> [threshold]
```

- `<log-file>`: the log file to analyze.
- `[threshold]`: optional positive integer; the alert is raised when the `ERROR` count reaches it. Default: 2.

Example input ([sample.log](sample.log)):

```text
2026-11-29T10:30:00 INFO Server started
2026-11-29T10:30:01 ERROR Connection failed
2026-11-29T10:30:02 DEBUG Cache miss
2026-11-29T10:30:03 info Lowercase severity
2026-11-29T10:30:04 WARN High CPU usage

2026-11-29T10:30:05 ERROR Disk full
2026-11-29T10:30:06 ERROR
just some text
```

```console
$ ./build/logguard sample.log
Total lines: 9
Valid: 4
Malformed: 5
INFO: 1
WARN: 1
ERROR: 2
Alert: yes (ERROR threshold: 2)

$ ./build/logguard sample.log 3
Total lines: 9
Valid: 4
Malformed: 5
INFO: 1
WARN: 1
ERROR: 2
Alert: no (ERROR threshold: 3)
```

The five malformed lines are `DEBUG` (unknown severity), `info` (severities are case-sensitive), the blank line,
`ERROR` with no message, and `just some text`.

### Exit codes

| Exit code | When |
|---|---|
| 0 | The file was analyzed, including when malformed lines were found or an alert was raised. |
| 1 | Invalid usage (wrong number of arguments), an invalid threshold, a file that cannot be opened, or a read failure. |

```console
$ ./build/logguard sample.log 0
Error: Invalid threshold: '0', non-Positive threshold.

$ ./build/logguard
Invalid arguments
Usage: logguard <log-file> [threshold]

$ ./build/logguard missing.log
Error: cannot open file missing.log
```

## Limitations

- One local file per run; no standard input, directories or multiple files.
- Timestamps are not validated: any single token is accepted.
- Severities are case-sensitive: only `INFO`, `WARN` and `ERROR` are valid.
- The alert is a single fixed rule (the `ERROR` count reaches the threshold); there is no machine learning yet.
- Read failures are handled (exit code 1) but are not covered by an automated test, because they are hard to
  trigger reliably.
- On macOS (libc++), a directory path opens successfully and reads as an empty file, so it is reported as
  `Total lines: 0` with exit code 0 instead of an error.

## Linux development environment

LogGuard is developed on macOS and also built, tested and debugged in an Ubuntu virtual machine.

### VM configuration

| Item | Value | Command |
|---|---|---|
| Host | macOS on Apple Silicon, UTM | |
| OS | Ubuntu 24.04.5 LTS | `lsb_release -ds` |
| Architecture | `aarch64` | `uname -m` |
| CPUs | 4 | `nproc` |
| RAM | 3.8 GiB | `free -h` |
| Disk | 39 GB | `df -h ~` |
| GCC / G++ | 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.2) | `gcc --version`, `g++ --version` |
| CMake | 3.28.3 | `cmake --version` |
| Git | 2.43.0 | `git --version` |
| GDB | 15.1 | `gdb --version` |
| Make | 4.3 | `make --version` |

### Connecting

Key-based SSH (Ed25519) with a host alias in `~/.ssh/config` on macOS:

```text
Host logguard-vm
    HostName <vm-ip>
    User <user>
    IdentityFile ~/.ssh/id_ed25519
    IdentitiesOnly yes
```

```bash
ssh logguard-vm
```

### Moving code between macOS and the VM

macOS is the single source of truth: code is edited and committed there, and copied to `~/logguard` in the VM
with `rsync`. From the repository root on macOS:

```bash
rsync -av --delete \
    --exclude='.git/' \
    --exclude='build/' \
    --exclude='build-*/' \
    --exclude='.DS_Store' \
    --exclude='.vscode/' \
    --exclude='docs/learning.zip' \
    --exclude='/tmp/' \
    --exclude='/CLAUDE.md' \
    ./ logguard-vm:~/logguard/
```

The excluded paths are build output, Git metadata, editor settings and local files that are not tracked by Git;
the VM needs only the tracked sources to build and test. `--delete` removes files in the VM that no longer
exist on macOS, so the VM stays an exact mirror; excluded paths, such as the VM's own `build/`, are never deleted.
Add `-n` for a dry run that lists the changes without making them.

We chose rsync because it allows us to maintain macOS as the single source of truth while using Ubuntu as a
separate environment for building, testing, and debugging. It enables fast, incremental synchronization without
requiring a Git commit and push for every experimental change. It also keeps platform-specific build artifacts
isolated, reducing the risk of compatibility issues between macOS and Linux.

### Building and testing in the VM

```bash
ssh logguard-vm
cd ~/logguard
rm -rf build
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/logguard sample.log > /tmp/sample.out
diff /tmp/sample.out tests/expected/sample.out && echo "IDENTICAL"
```

All 16 tests pass, and the sample output is identical to [tests/expected/sample.out](tests/expected/sample.out).

## Learning exercises

Small standalone exercises from the milestones (lifetime and RAII, copy and move, smart pointers, STL algorithms,
polymorphism, templates) are in [exercises/](exercises/). They are built with the project; run them from an
interactive menu:

```bash
./build/exercises/exercise
```

## Roadmap

The roadmap is planned, not implemented. Version 0.1.0 is the current release. The full plan, the V1 milestone
index and progress are in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

- **V1 — Foundations & Linux Integration (current):** C++ foundations (done in v0.1.0), then a Linux development
  workflow, POSIX file I/O, a Linux-specific application sharing the portable core, concurrency and atomics,
  optional SQLite persistence and HTTP API, Docker, CI, processes, pipes, signals, diagnostics and sanitizers.
- **V2 — Advanced C++ & Linux Systems Programming:** live log monitoring, multiple detection rules, thread pools,
  TCP ingestion with `epoll`, and a systemd service.
- **V3 — High-Performance & Embedded Linux Systems:** benchmarking and profiling, memory and cache optimization,
  embedded-oriented C++, cross-compilation and embedded Linux deployment.
- **V4 — Distributed Systems:** distributed log collection and analysis.
- **V5 — AI Infrastructure:** machine-learning detection and native C++ inference.
- **V6 — Product & Cloud Platform:** web dashboard and cloud deployment.
