# LogGuard — C++ and Linux Systems Project

**Current version:** V1 — Foundations & Linux Integration (Cycle 1 done in v0.1.0; L11–L12 done; L13 is next)
**Roadmap:** V1–V6 overview, with a detailed plan for V1 only. Replaces the original 27-milestone plan (M01–M27).
**Language:** C++20, used consistently.
**Product:** A log analysis, monitoring and anomaly-detection tool. It starts as a portable command-line analyzer (implemented, v0.1.0), gains a Linux-specific application that reuses the same core, and later grows into a live Linux monitor, a high-performance and embedded-capable system, and eventually a distributed, intelligent monitoring platform.
**Training goal:** Practical, demonstrable skills for junior C++, Linux, systems and embedded Linux software engineering roles. Every milestone produces a concrete deliverable.

## 1. Scope and behavior

The MVP analyzes one local text file per run. It reads lines incrementally, parses valid records, counts severity levels and malformed records, and reports an alert when the ERROR count reaches a configurable threshold. It retains counters and the current record, not the whole file. It does not use machine learning or predict failures.

Example input:

```text
2026-11-29T10:30:00 INFO Server started
2026-11-29T10:30:01 ERROR Connection failed
2026-11-29T10:30:02 WARN High CPU usage
```

Each record consists of a whitespace-separated timestamp token, severity (`INFO`, `WARN` or `ERROR`) and a non-empty message that may contain spaces. The timestamp is treated as text; calendar validation is outside scope. Blank lines, unknown severities and missing fields are malformed. Count and skip malformed records, but report file-open and read failures as fatal. Normal completion returns exit code 0, even when an alert is raised; invalid usage or I/O failure returns nonzero.

Example final invocation: `logguard sample.log 2` (threshold optional; default 2).

Example final output:

```text
Total lines: 3
Valid: 3
Malformed: 0
INFO: 1
WARN: 1
ERROR: 1
Alert: no (ERROR threshold: 2)
```

## 2. Architecture

### 2.1 Current architecture (v0.1.0, implemented)

```text
Log file -> File reading -> Line parsing -> Log analysis -> Console report
```

Start with one small executable. Add files and extract components only when doing so makes the code clearer or testable. Final responsibilities:

- CLI: input path, optional threshold, output and exit status.
- Reader: obtain lines from a file and report I/O failures.
- Parser: convert a line into a typed record or report malformed input.
- Analyzer: maintain counts and evaluate the threshold rule.

These are responsibilities, not mandatory classes or prescribed signatures. Prefer value semantics, standard-library containers and RAII. Do not introduce inheritance, dynamic allocation, smart pointers or templates into production code merely to demonstrate them. Learn those concepts through small separate exercises when they are not needed by the product.

Today this is implemented as the CMake targets `parser` and `analyzer` (portable libraries), `cli` (argument handling and the stream-based reading loop in `src/cli.cpp`) and the `logguard` executable, plus `exercises/` and `tests/`. ADRs 0001–0003 record the decisions behind this structure.

### 2.2 Target architecture: two application variants (planned)

Nothing in this subsection is implemented yet beyond §2.1. The repository will eventually provide two applications that share one core.

**LogGuard Portable** — standard C++20 only.
- Portable analysis engine, standard C++ file I/O and standard C++ concurrency.
- Minimal platform dependencies; builds and tests on macOS and Linux.
- Independently buildable and testable. Optional integrations (HTTP, SQLite) are never mandatory dependencies.

**LogGuard Linux** — reuses the shared core and adds POSIX and Linux functionality.
- In V1: a POSIX file reader, file-descriptor ownership, standard input through pipes, process integration exercises, signal handling, and Linux diagnostics.
- In later versions: `inotify`, `epoll`, TCP servers, systemd and embedded deployment. None of these are part of V1.

**Conceptual structure.**

```text
LogGuard
|-- Shared C++ core          parsing, analysis, detection, statistics, reporting, concurrency
|-- Portable application     standard C++ file reader, portable CLI          (logguard)
|-- Linux application        POSIX reader, Linux resource management,        (logguard_linux, Linux only)
|                            process integration, signal handling
|-- Optional integrations    HTTP, SQLite                                     (off by default)
|-- exercises/               C++ and Linux exercises, outside the products
|-- tests/  benchmarks/  scripts/  docs/
```

**Conceptual CMake targets.** `logguard_core` (today: `parser` + `analyzer`), `logguard` (today: `cli` + the executable) and `logguard_linux`. These names are conceptual; the developer adapts them to the existing conventions when a milestone justifies the change. No target is created or renamed by this document. `benchmarks/` appears only when a milestone needs it.

**Architectural rules.**
- The shared core doesn't depend on Linux-specific APIs or on optional integrations.
- Linux-specific components may depend on the shared core; never the reverse. Linux-only code is built only on Linux.
- The parser, analyzer and detection logic exist once; readers and front ends feed them.
- Platform-specific and optional dependencies are isolated behind CMake options or platform checks.
- Interfaces are introduced only for real use cases (a second implementation or a test double), not in advance.
- The existing structure is kept where it already satisfies these rules; there is no repository-wide refactoring in advance. The first real extraction is expected in L15/L16, when the POSIX reader needs the reading loop that lives in `src/cli.cpp` today.
- The §1 CLI contract of the portable application stays unchanged.

**Contracts for the Linux application in V1.**
- **Ownership:** one move-only RAII owner per descriptor, opened with `O_CLOEXEC` (L16).
- **Errors:** malformed records are counted, never fatal; open and read failures are fatal with the `errno` text (L15).
- **Concurrency:** the optional concurrent path uses one producer, one consumer and a bounded queue; every thread is joined (M19).
- **Shutdown:** on `SIGINT`/`SIGTERM`, stop reading, drain accepted work, report, release resources, exit with a documented code (L30).

## 3. Milestones — learning and implementation

Each milestone targets **one to two working days including study and implementation**. This is a planning target, not a deadline or a guarantee of mastery. If a milestone is too large, split it; do not add a long preliminary course. Demonstrate prior knowledge briefly and skip unnecessary repetition. Publish genuine working increments as soon as they exist.

The study lists below are the curriculum index. Copy only the current milestone's list into ChatGPT. Learn each topic separately with examples, short questions and one small exercise where useful. Claude should not produce the solution. A milestone may include a language exercise instead of an artificial product feature; keep the application working.

### M01 — Project setup and first executable

**Study topics:**
- C++ program structure: `main`, basic types, variables, conditions, loops, functions and standard output (brief diagnostic for familiar material).
- Source files, headers, declarations and definitions; preprocessing, compilation, object files and linking at a conceptual level.
- Compiler vs. linker vs. build system; use an installed C++ compiler without studying compiler internals.
- Basic CMake: `CMakeLists.txt`, project, language standard, executable target, configure/build/run; out-of-source builds.
- Basic Git: status, add, commit, push; ignore generated build artifacts.

**Implement:** Create a minimal C++ executable that prints the LogGuard name and a short usage message. Configure and build it using CMake. Add a minimal README and `.gitignore`. Do not create unused directories or libraries.

**Done when:** A clean build and execution succeed; the learner can explain how source code becomes an executable and reproduce the build from the command line. Commit and publish the first working version.

### M02 — Read a log file

**Study topics:**
- Functions, pass by value vs. reference, `const` references and basic const correctness.
- `std::string`, standard input/output and basic command-line arguments (`argc`, `argv`).
- `std::ifstream`, `std::getline`, stream states, EOF vs. read failure; introductory RAII.

**Implement:** Accept a file path, print its lines, count them and report missing paths, file-open failures and read failures. Process incrementally.

**Done when:** A sample file, empty file and missing file behave as expected; the learner can explain references and how the file is closed. Commit the working reader.

### M03 — Memory, lifetime and RAII

**Study topics:**
- Scope, object lifetime, automatic and dynamic storage duration (common stack/heap model).
- Pointers, dereferencing, `nullptr`, references, ownership vs. borrowing.
- `new`/`delete` fundamentals, leaks, dangling pointers and use-after-free; prefer automatic storage and standard-library ownership in real code.
- Constructors/destructors at an introductory level; RAII and deterministic resource cleanup.

**Implement:** Complete a small independent memory/lifetime exercise outside the application (e.g., compare automatic and dynamic objects, then demonstrate RAII cleanup). Review the reader's resource ownership and improve it only if a real issue exists. Do not replace `std::ifstream` with manual allocation.

**Done when:** The learner can reason about object lifetime, identify a dangling reference and demonstrate cleanup on scope exit; the reader still passes previous checks. Commit the exercise and any justified improvement.

### M04 — Parse structured records

**Study topics:**
- `struct`, `enum class`, initialization and basic value semantics.
- `std::string` operations, `std::istringstream` or equivalent standard-library parsing.
- Return values, const correctness, `std::optional`, input validation and recoverable errors.
- Introductory unit testing: test inputs, expected outputs and a small executable registered with CTest.
- Minimal header/source separation and include guards so the parser can be shared by the executable and the test (introduced early; deepened in M05).
- `assert` and `NDEBUG`: why `assert`-based checks disappear in Release builds (revisited in M10).

**Implement:** Parse each line into timestamp, severity and message; count and skip malformed lines. Isolate the parser enough to test it. Add a minimal automated parser test target; no external test framework is required.

**Done when:** Tests cover valid records, multi-word messages, unknown severity, blank lines and missing fields. Valid records remain accessible after the source line changes if they own their strings. The learner can explain why parse failure is not a fatal file error. Commit.

### M05 — Classes, modularity and separate compilation

**Study topics:**
- Classes and objects, public/private members, encapsulation, constructors, member initialization lists, destructors and const member functions.
- `struct` vs. `class`, composition, separating responsibilities.
- Header/source separation, include guards, declarations vs. definitions, separate compilation and linking in practice.
- CMake: adding sources to targets, basic library targets and `target_link_libraries` if needed for shared code and tests.

**Implement:** Introduce a small analyzer class that maintains valid/malformed counts. Separate parser, analyzer and CLI as appropriate. Keep the build and parser tests working; add a basic analyzer test.

**Done when:** The program reports correct valid/malformed counts; class invariants and ownership are clear; a clean build and tests succeed. The learner can explain the role of a header, source and target. Commit.

### M06 — Copy, move and smart pointers

**Study topics:**
- Copy construction and assignment; shallow vs. deep copy; value vs. reference semantics.
- Move construction and assignment, lvalues/rvalues at a practical introductory level, `std::move`, moved-from objects.
- Rule of Zero, Rule of Three and Rule of Five; relationship to RAII and resource ownership.
- `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`: ownership, transfer, shared lifetime and cycles at an introductory level.

**Implement:** Complete small standalone ownership exercises: compare copying and moving an object, transfer unique ownership and explain a shared-ownership example. Review LogGuard's value types and keep Rule of Zero where sufficient. Avoid adding smart pointers to the application without a genuine ownership need.

**Done when:** The learner can explain copy vs. move, why `std::move` itself does not move anything, why a `unique_ptr` cannot be copied, and when shared ownership is appropriate. The application still builds and tests pass. Commit the exercises.

### M07 — STL, algorithms and log analysis

**Study topics:**
- `std::vector`, `std::array`, `std::map`, `std::unordered_map`: intended use, basic operations and trade-offs.
- Iterators, range-based loops, iterator/reference invalidation at an introductory level.
- STL algorithms (e.g., `std::find_if`, `std::count_if`, `std::sort`) and lambda expressions.
- Basic time/space complexity and choosing suitable containers.

**Implement:** Extend the analyzer with per-severity counts and an ERROR alert at a fixed threshold of 2. Choose a simple representation; no need to use all studied containers. Use a small separate exercise to practice algorithms or containers not needed in the streaming implementation.

**Done when:** Counts match a hand-calculated sample; ERROR counts below, equal to and above the threshold work. The learner can justify the container choice and incremental processing. Add regression tests and commit. This is the first useful end-to-end detector and can be presented as a work in progress.

### M08 — Error handling and usable CLI

**Study topics:**
- Error handling with return values, `std::optional`, exceptions, `try`/`catch` and basic exception safety.
- Distinguishing expected bad input from fatal failures; nonzero exit codes and `std::cerr`.
- Numeric argument parsing and validation (e.g., `std::from_chars`); overflow and partial input.
- Basic debugging: reproduce a failure, inspect state, identify the cause and verify a fix.

**Implement:** Make the threshold configurable through an optional positive integer argument (default 2). Reject invalid arguments and thresholds. Ensure malformed input remains recoverable and I/O failures remain fatal. Add representative automated or command-line checks.

**Done when:** Valid, zero, negative, nonnumeric, overflowing and extra arguments behave as specified; existing parser and analyzer tests pass. The learner can justify the selected error-handling approach and fix a small bug. Commit.

### M09 — Interfaces, polymorphism and templates (fundamentals)

**Study topics:**
- Inheritance vs. composition; virtual functions, abstract classes, `override`, runtime polymorphism and virtual destructors for polymorphic ownership.
- Function and class templates; instantiation and compile-time vs. runtime polymorphism at an introductory level.
- When simple functions or value types are preferable to abstractions.

**Implement:** Write a small independent exercise with two interchangeable alert rules, then a small generic function or class. Compare the solutions with the existing concrete analyzer. Integrate an abstraction only if a concrete product requirement justifies it; otherwise retain the simple analyzer.

**Done when:** The learner can explain virtual dispatch, object slicing and the purpose of a virtual destructor, and instantiate a basic template independently. Existing application behavior is preserved. Commit the exercises and only justified product changes.

### M10 — Testing, documentation and first release

**Study topics:**
- Unit vs. integration/end-to-end testing, boundary cases, regression testing and readable test names.
- CMake/CTest: clean configure, build and test workflow; reliable test checks in Debug and Release configurations.
- Basic debugging, reproducible usage instructions and release documentation.

**Implement:** Consolidate the parser, analyzer and CLI checks; verify the final behavior against the contract in Section 1. Add sample data and expected output. Update README with actual build/test/run commands, features, limits and future roadmap. No new infrastructure.

**Done when:** Another developer can clone, build, test and run the program using the README; checks detect failures rather than silently passing in Release builds; the learner can explain the architecture, fix a small bug and describe a trade-off. Commit and optionally tag `v0.1.0`.

## 4. Learning workflow and progress

For each milestone:

1. Claude presents only the current study topics, required understanding, implementation objective and acceptance checks in a concise copyable form.
2. Study with ChatGPT in Hebrew, one topic at a time, using precise free sources, examples and short independent exercises or open questions. Keep a few personal notes. Do not request a project solution during learning.
3. Begin implementation when able to explain and apply the necessary ideas without a ready-made solution. If a gap appears, learn that topic and resume. For exercise-only concepts, a correct independent exercise is enough for this introductory scope.
4. Write and run the application or exercises yourself. Claude may review, explain errors, run verification commands and provide progressive hints; it must not implement or solve exercises unless explicitly asked.
5. Check the milestone's Done when criteria, explain the changes and record actual test results and learning sources. Commit the real work and update progress with the learner's approval before advancing.

No long diagnostic exams, formal mastery matrices, separate gate documents or extensive advance lesson generation. Understanding is assessed in the ChatGPT learning sessions; "the learner can explain…" items in the Done-when criteria below are not separately verified during code review. No paid course or external certificate is required. The core language exercises are intentional training, not additional product requirements. Continue interview practice separately for topics that need greater depth.

## 5. Practical learning policy

Every active milestone produces a concrete deliverable and has exactly one type:

| Type | Meaning | Examples |
| --- | --- | --- |
| **P — Project Feature** | A meaningful feature integrated into LogGuard | POSIX reader, concurrent processing, standard input, graceful shutdown, SQLite repository |
| **E — Practical Exercise** | A standalone implementation or experiment in `exercises/`, related to LogGuard or a real engineering problem | `std::thread` vs. pthreads, SPSC queue, race condition and fix, ELF inspection |
| **T — Engineering Tooling** | A reproducible engineering deliverable | build scripts, sanitizer configurations, debugging investigations, CI workflows, comparison reports from real runs |

- There are no theory-only milestones. Theory is taught when an implementation, exercise or engineering task needs it.
- A production feature is never added only to demonstrate a language feature.
- Exercises stay outside the production applications.
- **Alternating cycles.** Roughly ten C++ milestones are followed by a smaller Linux cycle that builds on them, then more advanced C++, then Linux again. Examples: C++ streams → POSIX reading; RAII → file descriptors; `std::thread` → pthreads; concurrency → thread inspection with Linux tools; application error handling → `errno` and signals.
- **Prior knowledge.** Familiar material (Linux basics, OS and architecture concepts) is checked with a short diagnostic at the start of a milestone; only the gaps are studied.
- **No fixed schedule.** Effort estimates are rough ranges per milestone, not deadlines.

## 6. Version roadmap (V1–V6)

V1–V3 are the primary professional learning objectives. V4–V6 are future extensions. Only V1 has detailed milestones; later versions get detailed learning files when they are planned. Every future topic will be tied to a practical exercise, an engineering task or a project feature.

| Version | Focus | Status |
| --- | --- | --- |
| **V1 — Foundations & Linux Integration** | Portable C++ foundations (done), Linux development and POSIX I/O, concurrency, optional HTTP and SQLite, Docker, CI, processes, pipes, signals, diagnostics | Current: Cycle 1 done (v0.1.0); L11–L12 done; L13 is next |
| **V2 — Advanced C++ & Linux Systems Programming** | Live monitoring application | Future |
| **V3 — High-Performance & Embedded Linux Systems** | Performance engineering and resource-constrained deployment | Future |
| **V4 — Distributed Systems** | Distributed log collection and analysis | Future |
| **V5 — AI Infrastructure** | ML-based detection and native inference | Future |
| **V6 — Product & Cloud Platform** | Web product and cloud deployment | Future |

**V2 — Advanced C++ & Linux Systems Programming.**
- *Advanced C++:* advanced OOP and design patterns, exception safety, advanced STL, ranges and views, `string_view` and `span`, lambdas and callable objects, variadic templates, perfect forwarding, concepts and type traits, `constexpr` and compile-time validation, advanced rule-based detection, time-window analysis.
- *Concurrent programming:* advanced synchronization, deadlock prevention, futures and promises, packaged tasks, thread pools, task scheduling, concurrent aggregation, cancellation, backpressure.
- *Linux systems programming:* streaming POSIX readers, `inotify`, `poll`, non-blocking I/O, log rotation, Linux timers, TCP and UDP, Unix domain sockets, `epoll`, multi-client networking, network buffering, systemd services, service diagnostics.
- *Product capabilities:* live log monitoring, multiple detection rules, advanced analysis, thread-pool processing, TCP log ingestion, multiple simultaneous clients, Linux service operation.

**V3 — High-Performance & Embedded Linux Systems.**
- *High-performance C++:* benchmarking, memory layout and alignment, cache locality, false sharing, allocation analysis, memory pools and PMR, zero-copy processing, lock-free integration experiments (including integrating the M21 queue), measured optimization, performance regression testing.
- *Advanced Linux:* advanced GDB and core dumps, profiling with `perf`, virtual memory, page faults, `mmap`, shared memory, semaphores, CPU affinity, resource limits, service recovery.
- *Embedded-oriented C++:* fixed-size buffers, bounded memory, bitwise operations, binary log formats, endianness, serialization, error handling without exceptions, C/C++ interoperability, hardware abstraction principles, resource-constrained operation.
- *Embedded Linux:* cross-compilation, toolchains and sysroots, QEMU, root filesystems, Buildroot, the boot process, serial communication, remote debugging with `gdbserver`, embedded deployment.

**V4 — Distributed Systems.** Distributed log collection, collection agents, a central analysis server, distributed processing, message queues, fault tolerance, retry and recovery, load balancing, distributed monitoring.

**V5 — AI Infrastructure.** Python data preparation, machine learning, feature engineering, model evaluation, ONNX export, native C++ inference, GPU acceleration, distributed inference. The original M16–M19 scope is reused when V5 is planned (the files are in the `v0.1.0` history).

**V6 — Product & Cloud Platform.** Web dashboard, React, real-time visualization, authentication, advanced database management, cloud deployment, infrastructure automation, production monitoring. The original M21, M26 and M27 scope is reused when V6 is planned (the files are in the `v0.1.0` history). No cloud resources are created without explicit approval of the provider and the cost.

## 7. V1 — Foundations & Linux Integration

### 7.1 Cycles and execution order

V1 has four learning cycles. **The execution order below is binding**; it follows the dependencies in §7.4. IDs share one number in execution order (01–33); the letter shows the track: `M` for C++ milestones and `L` for Linux milestones. M01–M10 keep their numbers; the other original IDs were renumbered (§7.3).

| Cycle | Name | Milestones |
| --- | --- | --- |
| 1 | C++ Foundations | M00 (planning), M01–M10 — **done** |
| 2 | Linux Foundations | L11 → L12 → L13 → L14 → L15 → L16 → L17 |
| 3 | C++ Concurrency and Application Foundations | M18 → M19 → M20 → M21 → M22 → M23 → M24 → M25 → M26 |
| 4 | Linux Processes and Concurrency | L27 → L28 → L29 → L30 → L31 → L32 → L33 |

M00 is the project planning represented by this document and the ADR convention; it has no learning file and no implementation.

**Adjustments to the recommended Cycle 3 order.** None to the sequence. Two prerequisites changed because their original targets left V1: M22 (SQLite) depended on the original M19 (ONNX Runtime, external library linking, now V5) and depends on L14 instead; M23 (HTTP API) also depends on L14 for linking its libraries. M25 (Docker) depends on L11/L12 instead of the original M11, and M26 (CI/CD) depends on L16 so that CI can build the Linux application.

### 7.2 Milestone index and progress

Progress is tracked here and in each file's `Status` section (`Not started`, `In progress`, `Done`). Status changes are made with the developer's approval. Effort is in hours: learning / implementation / testing and documentation. Cycle 1 milestones predate the P/E/T policy and keep their original files unchanged.

| # | ID | Milestone | Cycle | Type | Prerequisites | Effort (h) | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | M01 | [Project setup and first executable](learning/M01-project-setup.md) | 1 | — | — | — | Done |
| 2 | M02 | [Read a log file](learning/M02-read-log-file.md) | 1 | — | M01 | — | Done |
| 3 | M03 | [Memory, lifetime and RAII](learning/M03-memory-lifetime-raii.md) | 1 | — | M02 | — | Done |
| 4 | M04 | [Parse structured records](learning/M04-parse-records.md) | 1 | — | M02, M03 | — | Done |
| 5 | M05 | [Classes, modularity and separate compilation](learning/M05-classes-modularity.md) | 1 | — | M03, M04 | — | Done |
| 6 | M06 | [Copy, move and smart pointers](learning/M06-copy-move-smart-pointers.md) | 1 | — | M03, M05 | — | Done |
| 7 | M07 | [STL, algorithms and log analysis](learning/M07-stl-log-analysis.md) | 1 | — | M05, M06 | — | Done |
| 8 | M08 | [Error handling and usable CLI](learning/M08-error-handling-cli.md) | 1 | — | M07 | — | Done |
| 9 | M09 | [Interfaces, polymorphism and templates (fundamentals)](learning/M09-polymorphism-templates.md) | 1 | — | M05, M06 | — | Done |
| 10 | M10 | [Testing, documentation and first release](learning/M10-testing-docs-release.md) | 1 | — | M04–M09 | — | Done |
| 11 | L11 | [Linux Development Workflow](learning/L11-linux-dev-workflow.md) | 2 | T | M10 | 1–2 / 1–2 / 1 | Done |
| 12 | L12 | [Bash and Build Automation](learning/L12-bash-build-automation.md) | 2 | T | L11 | 2–3 / 2–3 / 1 | Done |
| 13 | L13 | [GCC, Clang and Compilation](learning/L13-gcc-clang-compilation.md) | 2 | T | L12 | 2–3 / 2–3 / 1–2 | Not started |
| 14 | L14 | [ELF and Linking](learning/L14-elf-linking.md) | 2 | E | L13 | 3–4 / 2–4 / 1–2 | Not started |
| 15 | L15 | [POSIX File I/O](learning/L15-posix-file-io.md) | 2 | P | L13, M03, M08 | 3–4 / 4–6 / 2–3 | Not started |
| 16 | L16 | [RAII File Descriptor Management](learning/L16-raii-file-descriptors.md) | 2 | P | L15, M06 | 3–4 / 3–5 / 2–3 | Not started |
| 17 | L17 | [Linux Debugging Fundamentals](learning/L17-linux-debugging.md) | 2 | T | L16 | 3–4 / 3–5 / 1–2 | Not started |
| 18 | M18 | [Multithreading Fundamentals](learning/M18-multithreading.md) | 3 | E | M06, M07, L12 | 3–5 / 3–4 / 1–2 | Not started |
| 19 | M19 | [Concurrent Log Analysis](learning/M19-concurrent-analysis.md) | 3 | P | M18 | 3–5 / 6–9 / 2–3 | Not started |
| 20 | M20 | [Atomics and Memory Model](learning/M20-atomics-memory-model.md) | 3 | E | M18, M19 | 4–6 / 3–4 / 1–2 | Not started |
| 21 | M21 | [Lock-Free SPSC Queue](learning/M21-spsc-queue.md) | 3 | E | M20 | 3–5 / 4–6 / 2–3 | Not started |
| 22 | M22 | [SQLite Persistence](learning/M22-sqlite-persistence.md) | 3 | P | M10, L14 | 3–4 / 4–6 / 2–3 | Not started |
| 23 | M23 | [HTTP API](learning/M23-http-api.md) | 3 | P | M10, L14 | 3–5 / 5–8 / 2–3 | Not started |
| 24 | M24 | [HTTP Analysis History](learning/M24-http-history.md) | 3 | P | M18, M23, M22 | 2–4 / 4–6 / 2–3 | Not started |
| 25 | M25 | [Docker](learning/M25-docker.md) | 3 | T | L11, L12 | 2–3 / 2–4 / 1–2 | Not started |
| 26 | M26 | [CI/CD](learning/M26-ci-cd.md) | 3 | T | L12, L13, L16 | 2–3 / 3–5 / 1–2 | Not started |
| 27 | L27 | [Processes](learning/L27-processes.md) | 4 | E | L16 | 2–4 / 2–4 / 1–2 | Not started |
| 28 | L28 | [Pipes and Redirection](learning/L28-pipes-redirection.md) | 4 | P | L15, L16, L27 | 2–3 / 3–5 / 2–3 | Not started |
| 29 | L29 | [POSIX Threads](learning/L29-posix-threads.md) | 4 | E | M18, M19 | 2–4 / 2–4 / 1–2 | Not started |
| 30 | L30 | [Signals and Graceful Shutdown](learning/L30-signals-graceful-shutdown.md) | 4 | P | L28, M19 | 3–5 / 4–6 / 2–3 | Not started |
| 31 | L31 | [Process and Thread Diagnostics](learning/L31-process-thread-diagnostics.md) | 4 | T | L17, L29, M19 | 2–3 / 2–3 / 1–2 | Not started |
| 32 | L32 | [Sanitizers and Memory Diagnostics](learning/L32-sanitizers-memory-diagnostics.md) | 4 | T | L17, M19, M20, M21, M26 | 3–4 / 3–5 / 2–3 | Not started |
| 33 | L33 | [V1 Linux Integration and Release](learning/L33-v1-linux-integration-release.md) | 4 | T | L30, L31, L32, M25, M24 | 1–2 / 4–8 / 3–5 | Not started |

**Counts.** 33 practical development milestones: 12 completed (M01–M10, L11, L12), 9 remaining C++ milestones (M18–M26) and 12 remaining Linux milestones (L13–L17, L27–L33). M00 is excluded, and the original M11 is counted only through its replacements (L15, L16). **Remaining: 21** — 8 project features (L15, L16, M19, M22, M23, M24, L28, L30), 6 practical exercises (L14, M18, M20, M21, L27, L29) and 7 engineering tooling milestones (L13, L17, M25, M26, L31, L32, L33).

**Estimated remaining effort.** About 155–249 hours: learning 54–84, implementation 68–110, testing and documentation 33–55. These are rough ranges for planning, not a schedule or a deadline.

**Optional integrations.** M23, M22 and M24 are required V1 milestones, but the features they build are optional components: they are enabled by CMake options, off by default, and the portable core never depends on them.

### 7.3 Mapping from the original identifiers

| Original (v0.1.0 plan) | Current |
| --- | --- |
| M00–M10 | Unchanged and completed (Cycle 1) |
| M11 | Replaced: its objectives are in L15 (POSIX file I/O) and L16 (RAII descriptors); the Linux build is in L11. The file stays in the `v0.1.0` history |
| M12, M13 | M18, M19 |
| M22, M23 | M20, M21 |
| M24 | M22 |
| M20 | M23 |
| M25 | M24 |
| M14, M15 | M25, M26 |
| M16–M19 | Deferred to V5 |
| M21, M26, M27 | Deferred to V6 |

The left column uses the original numbers. Some of them (M18–M26) are reused with a different meaning in the current plan, so "original M19" means the ONNX milestone, while "M19" alone means Concurrent Log Analysis.

Material from discarded planning revisions was reused where relevant in the L-milestones and in the V2/V3 scope above; the revisions themselves were removed.

### 7.4 Dependency map

Every prerequisite is a completed milestone or appears earlier in the §7.1 order. The graph has no cycles, and no V1 milestone depends on V2–V6 work.

| ID | Prerequisites | Required by |
| --- | --- | --- |
| L11 | M10 | L12, M25 |
| L12 | L11 | L13, M18, M25, M26 |
| L13 | L12 | L14, L15, M26 |
| L14 | L13 | M22, M23 |
| L15 | L13, M03, M08 | L16, L28 |
| L16 | L15, M06 | L17, M26, L27, L28 |
| L17 | L16 | L31, L32 |
| M18 | M06, M07, L12 | M19, M20, M24, L29 |
| M19 | M18 | M20, L29, L30, L31, L32 |
| M20 | M18, M19 | M21, L32 |
| M21 | M20 | L32 |
| M22 | M10, L14 | M24 |
| M23 | M10, L14 | M24 |
| M24 | M18, M23, M22 | L33 |
| M25 | L11, L12 | L33 |
| M26 | L12, L13, L16 | L32 |
| L27 | L16 | L28 |
| L28 | L15, L16, L27 | L30 |
| L29 | M18, M19 | L31 |
| L30 | L28, M19 | L33 |
| L31 | L17, L29, M19 | L33 |
| L32 | L17, M19, M20, M21, M26 | L33 |
| L33 | L30, L31, L32, M25, M24 | — |

```mermaid
flowchart LR
  subgraph C1["Cycle 1 — done"]
    M10
  end
  subgraph C2["Cycle 2 — Linux Foundations"]
    L11
    L12
    L13
    L14
    L15
    L16
    L17
  end
  subgraph C3["Cycle 3 — C++ Concurrency and Application Foundations"]
    M18
    M19
    M20
    M21
    M22
    M23
    M24
    M25
    M26
  end
  subgraph C4["Cycle 4 — Linux Processes and Concurrency"]
    L27
    L28
    L29
    L30
    L31
    L32
    L33
  end
  M10 --> L11
  L11 --> L12
  L12 --> L13
  L13 --> L14
  L13 --> L15
  L15 --> L16
  L16 --> L17
  L12 --> M18
  M18 --> M19
  M18 --> M20
  M19 --> M20
  M20 --> M21
  M10 --> M22
  L14 --> M22
  M10 --> M23
  L14 --> M23
  M18 --> M24
  M23 --> M24
  M22 --> M24
  L11 --> M25
  L12 --> M25
  L12 --> M26
  L13 --> M26
  L16 --> M26
  L16 --> L27
  L15 --> L28
  L16 --> L28
  L27 --> L28
  M18 --> L29
  M19 --> L29
  L28 --> L30
  M19 --> L30
  L17 --> L31
  L29 --> L31
  M19 --> L31
  L17 --> L32
  M19 --> L32
  M20 --> L32
  M21 --> L32
  M26 --> L32
  L30 --> L33
  L31 --> L33
  L32 --> L33
  M25 --> L33
  M24 --> L33
```

Prerequisites on other completed milestones (M03, M06, M07, M08) appear in the table but are omitted from the diagram.

### 7.5 Engineering decision records

Lightweight ADRs in `docs/adr/NNNN-short-title.md` (Status, Context, Alternatives considered, Decision and reasoning, Consequences and trade-offs, Supporting measurements where applicable), written in the milestone where the decision is made, from the developer's own decision and rationale. A replaced decision gets a new ADR that supersedes the old one. Existing: 0001–0003. Required in V1:
- **0004 (L16):** stream-based vs. POSIX-based file I/O.
- **0005 (M19):** sequential vs. concurrent processing.
- **0006 (M23):** HTTP/JSON library choice and the isolation of optional integrations.

Other milestones record smaller decisions in the README or in code comments.

### 7.6 Definition of V1 completion

V1 is complete when:
- all 33 practical milestones (M01–M10, M18–M26, L11–L17 and L27–L33) are `Done`, with their acceptance criteria verified;
- the portable application builds and passes its tests on macOS and Linux, and the Linux application builds and passes its tests on Ubuntu, in Debug and Release;
- the sanitizer configurations are clean and CI is green;
- the optional HTTP and SQLite integrations pass their tests when enabled, and the project builds without them;
- the §1 contract is unchanged, and the v0.1.0 end-to-end test passes unchanged;
- ADRs 0004–0006 exist, and the README and this document match the implementation;
- L33's validation report and demonstration procedure exist.

The developer decides whether and when to tag and publish a V1 release.

## 8. Repository, build and documentation

- `README.md`: description, build, test and run instructions, and a short roadmap.
- `docs/ARCHITECTURE.md` (this document): the single source of truth for scope, architecture, the version roadmap, the V1 plan and progress.
- `docs/learning/`: one file per active V1 milestone (`MNN-*.md`, `LNN-*.md`). M01–M10 keep their original format; the remaining V1 files use the current format (Status, Version, Learning Cycle, Deliverable Type, Prerequisites, Objective, Learning Topics, Practical Task, Scope Boundaries, Acceptance Criteria, Validation, Engineering Decisions, Estimated Effort, Learning Resources, Personal Notes).
- `docs/learning/` contains only V1 learning files, with no subfolders. Replaced (original M11) and deferred (original M16–M19, M21, M26, M27) files are not kept there; they remain in the Git history at `v0.1.0`. Detailed files for V2–V6 are written only when those versions are planned.
- `docs/adr/`: engineering decision records (§7.5).
- Repository layout grows only when a milestone needs it: `scripts/` (L12), Linux-only sources (L15/L16), `exercises/` subfolders as needed, Docker files (M25), `.github/workflows/` (M26).

Never fabricate notes, progress or completed work. Documentation, code, comments and commits are in English; tutoring with ChatGPT is in Hebrew. Archive older architectures outside the active documents.

## 9. Development environment

- **macOS (Apple Silicon, 16 GB RAM)** with AppleClang and CMake. The portable application must keep building and passing its tests here.
- **Ubuntu Server ARM64 VM in UTM** (existing), reached over SSH, with GCC, CMake, Git and GDB; Clang, Valgrind and Docker are installed by the milestones that need them. All Linux-specific work is built, tested and diagnosed here. Tool versions are recorded by command (L11, L13), not assumed.
- **Linux CI runners** (M26) provide a second Linux environment, usually x86-64, and the fallback for TSan (L32).
- Software is installed only when a milestone needs it; steps that need `sudo` are documented.

| Tool | Milestone | Known VM limitation | Alternative |
| --- | --- | --- | --- |
| TSan | L32 | Can fail with "unexpected memory mapping" under high ASLR entropy | Lower `vm.mmap_rnd_bits` (needs `sudo`), or run TSan in CI |
| GDB attach | L31 | `ptrace_scope` blocks attaching to a running process | Start the process under GDB, or adjust `ptrace_scope` with `sudo` |
| Timing | M19, M21, L31 | Shared, noisy vCPUs | Repeated runs, median and spread; results are relative, not hardware claims |

## 10. C++ and Linux coverage (V1)

| Area | Milestones |
| --- | --- |
| Program structure, compilation stages, headers, separate compilation | M01, M04, M05, L13 |
| Functions, references, `const`, `std::string`, streams | M02, M04 |
| Memory, lifetime, RAII, ownership | M03, M06, L16 |
| Classes, encapsulation, copy/move, Rule of Zero/Three/Five, `noexcept`, `std::exchange` | M05, M06, L16 |
| STL containers, iterators, algorithms, lambdas, complexity | M07 |
| Error handling: `std::optional`, exceptions, exception safety, `std::error_code`/`std::system_error` | M04, M08, L16 |
| Inheritance, virtual functions, templates | M09 |
| Testing: unit, CLI, end-to-end, concurrency, integration, regression | M04, M10, M19, M23, M24, L33 |
| Threads, mutexes, deadlock, `std::jthread` | M18 |
| Condition variables, bounded queues, producer-consumer, error propagation between threads | M19 |
| Atomics, compare-and-swap, memory ordering, lock-free progress | M20, M21 |
| External libraries, optional dependencies (SQLite, HTTP, JSON) | M23, M22, M24 |
| Linux workflow: SSH, filesystem, permissions, environment, packages, Git across machines | L11 |
| Bash scripting and build automation | L12 |
| GCC/Clang, warnings, Debug/Release | L13 |
| ELF, static and shared libraries, dynamic loader, name mangling, ABI | L14 |
| System calls, file descriptors, `open`/`read`/`close`/`lseek`, `errno`, `EINTR` | L15, L16 |
| Processes: `fork`, `exec`, `waitpid`, zombies, descriptor inheritance | L27 |
| Pipes, `dup2`, redirection, standard input | L28 |
| POSIX threads and their relationship to `std::thread` | L29 |
| Signals, async-signal safety, graceful shutdown, `SIGPIPE` | L30 |
| Debugging and diagnostics: GDB, `strace`, Valgrind, `/proc`, `lsof`, `ps`/`top`, context switches | L17, L31 |
| Undefined behavior and sanitizers (ASan, LSan, UBSan, TSan) | L32 |
| Docker | M25 |
| CI/CD (GitHub Actions) | M26, L32 |
| Release engineering: validation, documentation, demonstration | M10, L33 |

## 11. Version boundaries and deferred functionality

**Not in V1** (planned for later versions, §6): live monitoring, `inotify`, `poll`/`epoll`, non-blocking I/O, log rotation, timers, sockets and TCP/UDP servers, systemd services (V2); thread pools, futures, packaged tasks, ranges, concepts, advanced detection rules (V2); benchmarking methodology, `perf`, cache and memory-layout optimization, `mmap`, shared memory, production integration of the SPSC queue, core-dump analysis, embedded and cross-compilation work (V3); distributed collection (V4); machine learning and ONNX (V5); web dashboards, React, authentication and cloud deployment (V6).

**Excluded unless explicitly approved:** kernel development and device drivers, C++20 modules and coroutines, advanced template metaprogramming, package managers without a real dependency need, microservice architectures, and algorithm or interview practice (continued separately).

LogGuard remains a portfolio and learning project, not a production monitoring platform.
