# LogGuard — Junior C++ Project

**Version:** 3.4 — Junior MVP, C++ fundamentals and incremental systems, AI, full-stack and cloud roadmap  
**Supersedes:** Version 3.3 (same 27 milestones; 3.4 fixes C++20, per-milestone learning files, English documentation and M04 testing prerequisites)  
**Language:** C++20, used consistently.  
**Product:** Start with a command-line tool that reads text logs, summarizes events and reports a simple rule-based alert; then add Linux systems programming, concurrency, Docker/CI, ML, native inference, HTTP and a small web dashboard in working increments; later add a focused lock-free queue experiment, SQLite persistence, React and a small cloud deployment.  
**Training goal:** Learn essential C++ and build a working portfolio project independently, in small increments. Extend it into systems and applied ML engineering only after the first usable release. The selected extensions in Section 6 are planned, not prerequisites for the MVP.

## 1. Scope and behavior

The MVP analyzes one local text file per run. It reads lines incrementally, parses valid records, counts severity levels and malformed records, and reports an alert when the ERROR count reaches a configurable threshold. It retains counters and the current record, not the whole file. It does not use machine learning or predict failures.

Example input (`sample.log`):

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

```text
Log file -> File reading -> Line parsing -> Log analysis -> Console report
```

Start with one small executable. Add files and extract components only when doing so makes the code clearer or testable. Final responsibilities:

- CLI: input path, optional threshold, output and exit status.
- Reader: obtain lines from a file and report I/O failures.
- Parser: convert a line into a typed record or report malformed input.
- Analyzer: maintain counts and evaluate the threshold rule.

These are responsibilities, not mandatory classes or prescribed signatures. Prefer value semantics, standard-library containers and RAII. Do not introduce inheritance, dynamic allocation, smart pointers or templates into production code merely to demonstrate them. Learn those concepts through small separate exercises when they are not needed by the product.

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

## 5. Minimal repository and build

Initially retain only `README.md`, `docs/ARCHITECTURE.md` (this document) and one learning file per milestone under `docs/learning/` (`M01-*.md` … `M27-*.md`). Each learning file contains only the milestone title, status, estimated duration, learning topics (before and during implementation), implementation task, acceptance criteria, learning resources actually used and short personal notes. There is no separate progress file. Never fabricate notes or completed work.

- M01: add `main.cpp` (or `src/main.cpp`), `CMakeLists.txt` and `.gitignore`; ignore the build directory.
- M02: add sample input as needed.
- M03: add `exercises/` for independent learning code; keep exercises outside the production executable.
- M04: add `tests/` and the first CTest target.
- M05: organize `src/` and `include/` only as needed; avoid empty or speculative directories.

**Engineering ADRs.** Record major engineering decisions as short Architecture Decision Records in `docs/adr/`,
one file per decision (`NNNN-short-title.md`), each containing Status, Context, Decision, Alternatives considered and
Consequences. A decision is major when it chooses between viable alternatives with lasting consequences beyond the
current milestone: build and module structure, external dependencies, error-handling strategy, concurrency model,
data formats and persistence, interfaces between components, and deployment. Local implementation details, naming
and formatting are not ADRs. Most milestones add none; likely candidates are M04 (shared parser library and test
approach), M05, M08, M13, M19–M20, M23–M24 and M27. Write an ADR in the milestone where the decision is made, from the
developer's own decision and rationale; when a later decision replaces one, mark the old ADR as superseded rather
than editing it.

Use the existing macOS or Linux toolchain. A Linux setup, compiler internals, Docker or a particular compiler brand is not a prerequisite. All repository documentation (including personal notes in the learning files), source code, comments and commits are English. Interactive tutoring with ChatGPT is in Hebrew. Archive the older architectures outside the active repository. Introduce Linux and Docker at the milestones below, not during initial setup.

## 6. Planned extensions — after v0.1.0

These milestones are part of the agreed roadmap, not an optional technology wish list. The first ten milestones remain unchanged. Each later milestone also targets one to two working days of study and implementation; split it when necessary rather than rushing understanding or expanding a single task. No detailed lessons or implementation scaffolding for future milestones should be generated now. Maintain a working CLI throughout, and publish each useful increment. Where a dependency or tool version must be selected, check compatibility when that milestone starts.

### M11 — Linux systems programming: file I/O

**Study topics:**
- Linux shell basics, paths, permissions, processes and exit status.
- POSIX file descriptors, `open`, `read`, `close`, return values and `errno`.
- Partial reads, end of file and resource lifetime; comparison with C++ streams.

**Implement:** Build and run LogGuard in a Linux environment (native Linux or VM if needed). Create a small standalone POSIX file-reading exercise with correct cleanup. Compare its behavior with the existing stream reader; keep the production reader unchanged unless a concrete improvement is justified.

**Done when:** The CLI builds and passes tests on Linux; the learner can explain a file descriptor and handle read errors and partial reads in the exercise. Record the Linux build commands and commit.

### M12 — Multithreading fundamentals

**Study topics:**
- Processes vs. threads, `std::thread`, joining and thread lifetime (or `std::jthread` if using C++20).
- Shared state, race conditions, mutexes, lock guards and basic deadlock prevention.
- Independent work and result aggregation.

**Implement:** Add a small standalone exercise that processes two independent inputs concurrently and merges their results. Keep the sequential CLI working.

**Done when:** Threads terminate cleanly; counts match a sequential reference over repeated runs; the learner explains races and the chosen synchronization. Commit.

### M13 — Concurrent log analysis

**Study topics:**
- Producer-consumer, condition variables and bounded queues at a basic practical level.
- Ownership transfer between threads, backpressure, EOF and orderly shutdown.

**Implement:** Add an optional concurrent reader/analyzer path using a bounded queue and one consumer. Retain the sequential path as a reference. Do not add a generic thread pool or lock-free data structure in this milestone; M22–M23 cover atomics and a separate lock-free experiment.

**Done when:** Sequential and concurrent reports agree; empty, malformed and larger inputs terminate correctly; the queue is bounded and no records are silently dropped. Test shutdown and record a simple timing comparison without promising a speedup. Commit; split queue and integration work if needed.

### M14 — Docker

**Study topics:**
- Images vs. containers, Dockerfile, build context, layers and bind mounts.
- Build/run commands, exit codes and basic container reproducibility.

**Implement:** Create a small Linux container for building and running the existing C++ CLI; document how to analyze a mounted sample file. No orchestration or production infrastructure.

**Done when:** A clean image build succeeds and the sample output agrees with the local run. Commit.

### M15 — CI/CD basics

**Study topics:**
- Continuous integration, continuous delivery vs. deployment, workflow triggers, jobs, steps and artifacts.
- Basic GitHub Actions workflow for configure, build and CTest on Linux.

**Implement:** Run the existing build and tests automatically on pushes and pull requests. Add a simple manual or tag-triggered build artifact for delivery. No automatic deployment to a paid service.

**Done when:** CI passes on a clean runner and fails on an intentionally broken test (then restore it); a build artifact is produced by the delivery workflow. Commit and document the workflow.

### M16 — Python and log data preparation

**Study topics:**
- Python functions, collections, virtual environments and dependency files; CSV and basic pandas usage.
- Labeled log events, feature vectors, fixed-count windows, label definition and data leakage.
- Chronological train/validation/test splits and train-only fitting.

**Implement:** Use a small documented labeled log dataset or subset (e.g., BGL after verifying its format and license). Define one simple versioned numerical feature schema based on severity counts or another justified signal, isolate labels from inference features, and create reproducible chronological splits. Use a small adapter if the dataset format differs from the MVP. Establish a common feature contract for later C++ inference; do not implement complex template mining.

**Done when:** A small repeatable dataset preparation run produces documented features, labels and disjoint splits without target leakage. Record provenance and keep large datasets out of Git. Commit. Split dataset adaptation into its own step if necessary.

### M17 — Machine learning baseline

**Study topics:**
- Supervised classification, feature/label separation, logistic regression, rule-based baselines.
- Precision, recall, F1, confusion matrix, class imbalance and threshold selection.
- scikit-learn fit/predict and reproducible evaluation.

**Implement:** Train one simple classifier in Python and compare it with a rule baseline on the same data and label definition. Choose preprocessing, model settings and thresholds using training/validation only, then evaluate the frozen choices on held-out test data. Record metrics and limitations; do not require ML to outperform the rule.

**Done when:** Training and evaluation are reproducible, the test set is not used for tuning, and the learner can explain false positives/negatives and the measured results. Commit.

### M18 — ONNX model export

**Study topics:**
- Training vs. inference, model serialization, ONNX graphs, tensor shapes and data types.
- Feature ordering, preprocessing consistency, model versioning and conversion validation.

**Implement:** Export the supported Python model (including required preprocessing where supported) to ONNX using compatible tools, and compare its outputs with the original Python model on a small fixed fixture.

**Done when:** The exported model has documented input/output contracts and matches the original within an appropriate recorded tolerance. Commit model metadata and reproducible export instructions.

### M19 — ONNX Runtime in C++

**Study topics:**
- External libraries and basic CMake dependency linking.
- ONNX Runtime sessions, input/output tensors, inference errors and RAII.
- Training/inference feature parity and contract testing.

**Implement:** Add an optional native C++ inference mode using the existing feature contract. Keep the rule detector available. Ensure feature extraction agrees with the Python training path using shared fixtures. No Python process should be needed during native inference.

**Done when:** C++ inference agrees with the verified reference on fixtures, missing/incompatible models produce understandable errors, and the rule-only CLI remains usable. Commit. Split dependency setup and integration if needed.

### M20 — HTTP API

**Study topics:**
- HTTP methods, status codes, request/response bodies and JSON.
- Basic C++ HTTP library integration, input validation and separation of transport from business logic.
- Request size limits and safe handling of untrusted input.

**Implement:** Create a small local HTTP server exposing a health endpoint and an analysis endpoint accepting bounded log text (not arbitrary server file paths). Reuse the existing analyzer and return structured JSON. No authentication, database or public deployment in this milestone; bind locally by default. Persistence and restricted cloud deployment are later milestones.

**Done when:** Valid requests return expected results, invalid or oversized input is rejected, and the CLI/tests still work. Document the API and commit.

### M21 — Minimal web dashboard

**Study topics:**
- HTML, CSS and basic JavaScript, forms, Fetch API, JSON and asynchronous requests.
- Loading/error states and safe rendering of untrusted text.

**Implement:** Build a single local web page that accepts sample log text, invokes the API and shows severity counts and alerts. Use plain HTML/CSS/JavaScript; no React, WebSocket or database required at this stage. M24–M26 add persistence and React incrementally. Serve from the same origin where practical.

**Done when:** The dashboard shows the same analysis as the CLI on equivalent input, handles errors and does not render log content as executable HTML. Update README with a reproducible demo and commit. Optionally tag the extended release `v0.2.0`.

### M22 — Atomics and the C++ memory model

**Study topics:**
- `std::atomic`, atomic vs. non-atomic access, data races, read-modify-write and `compare_exchange` at a practical introductory level.
- Happens-before, sequential consistency, acquire/release and relaxed ordering; visibility vs. atomicity.
- Blocking vs. lock-free vs. wait-free progress; `is_lock_free` and platform-dependent guarantees.

**Implement:** Write small standalone exercises comparing a mutex-protected counter with an atomic counter, and a safe acquire/release publication example. Keep the production queue unchanged.

**Done when:** Repeated runs agree with the expected result; the learner can explain why an atomic counter does not automatically make compound operations thread-safe, and justify the memory ordering in the publication example. Record the platform's atomic lock-free capability. Commit.

### M23 — Lock-free data structures: bounded SPSC queue

**Study topics:**
- Fixed-capacity ring buffer, producer/consumer indices, wraparound and full/empty behavior.
- Single-producer/single-consumer (SPSC) constraints and acquire/release synchronization; lock-free progress and data lifetime.
- Basic concurrency stress tests and fair timing comparisons; why stress tests alone cannot prove correctness.

**Implement:** Build a small, independently tested SPSC ring buffer for simple values as an exercise. Use fixed storage and no dynamic allocation in push/pop; avoid MPMC, general-purpose reclamation, ABA solutions or custom allocators. Compare against a mutex-based equivalent. Keep the existing bounded blocking queue as the default; optionally integrate the SPSC path only if its ownership, shutdown and backpressure contracts are preserved and the learner explicitly approves.

**Done when:** Tests cover empty/full, wraparound, ordering and repeated producer/consumer runs without missing or duplicate items. The learner explains why the memory ordering is correct under SPSC assumptions and records whether the underlying atomics are lock-free on the tested platform. Document measured results without claiming a guaranteed speedup or production-grade correctness. Commit. Split theory and implementation further if needed.

### M24 — SQL and SQLite persistence

**Study topics:**
- Relational tables, primary keys, simple SQL (`CREATE`, `INSERT`, `SELECT`, `ORDER BY`, `LIMIT`) and basic transactions.
- SQLite connections, prepared statements, bound parameters, error handling and RAII for database resources.

**Implement:** Add a small SQLite-backed repository for analysis summaries (timestamp, counts, detector mode, alert result). Use a local database file outside Git and a reproducible schema initialization step. Store summaries only, not raw log messages or uploaded files. Keep persistence optional for the standalone CLI.

**Done when:** A summary survives a process restart; multiple summaries can be retrieved in a deterministic order; invalid inputs and database errors are handled; isolated tests use a temporary database. Explain why bound parameters matter. Commit.

### M25 — Persistent HTTP analysis history

**Study topics:**
- API contracts, JSON serialization, HTTP errors, bounded result sets and basic database access from request handlers.
- Separation of HTTP handlers, analysis and persistence; transactions and safe access from concurrent requests.

**Implement:** Save completed analyses through the existing local HTTP API and add a read-only endpoint returning recent summaries with a capped limit. Use a simple safe connection strategy or serialized database access. Do not add user accounts, an ORM, arbitrary SQL or log-file uploads.

**Done when:** Integration tests verify creation, retrieval after restart, result limits and database failure handling. The original CLI and analysis endpoint still work; raw logs are not retained. Document the API and commit.

### M26 — React dashboard

**Study topics:**
- React function components, props, state, event handlers, lists and controlled inputs.
- Fetching API data, loading/error states and basic frontend build tooling (e.g., Vite, after checking compatibility).

**Implement:** Replace or complement the vanilla dashboard with a small React single-page interface showing analysis results and recent history. Reuse the existing API; prefer a same-origin deployment. No router, Redux, TypeScript requirement or elaborate design system.

**Done when:** The frontend builds reproducibly, submits valid input, shows analysis results and history, and handles API errors and empty states. Untrusted content is rendered as text. The learner can explain component state and the request flow. Document and commit.

### M27 — Cloud deployment and delivery

**Study topics:**
- Cloud compute/container hosting, basic networking, environment configuration, persistent storage, secrets and cost awareness.
- Container image delivery, health checks, deployment logs, HTTPS and access control; release and rollback basics.

**Implement:** Select one suitable cloud provider/service at this milestone after verifying costs and compatibility. Deploy the existing backend container and built React UI with persistent SQLite storage on a single instance. Reuse CI to build/test and publish a versioned artifact; deploy manually or with an explicitly approved protected workflow. Keep the analysis/history endpoints private or behind verified access control; no public writable unauthenticated API. A public demo, if desired, may show synthetic precomputed results only. Do not introduce Kubernetes, microservices or managed databases by default.

**Done when:** A permitted user can reach the deployed demo over a protected connection; health checks and sample analysis pass; persistence survives a restart; secrets are not in Git or images; logs do not expose raw input. Document deployment, rollback, expected costs, billing alerts and teardown. Stop or remove billable resources when no longer needed. Commit. Split into packaging, access control and deployment sub-milestones if needed; do not expose a live service before its access and input limits are verified.

## 7. Release boundaries and excluded scope

| Release | Milestones | Outcome |
| --- | --- | --- |
| v0.1.0 | M01–M10 | Standalone C++ CLI with tests and core language training |
| Systems increment | M11–M15 | Linux experience, bounded concurrency, Docker and CI/CD |
| ML increment | M16–M19 | Reproducible Python ML and native C++ ONNX inference |
| Extended release | M20–M21 | Local HTTP API and small browser dashboard |
| Advanced concurrency increment | M22–M23 | Atomics, memory ordering and a tested SPSC queue experiment |
| Full-stack increment | M24–M26 | SQLite persistence, history API and React dashboard |
| Cloud increment | M27 | Restricted cloud deployment and reproducible delivery |

The initial MVP targets 10–20 working days. The expanded 27-milestone roadmap nominally targets 27–54 working days at one to two days per milestone, excluding any splits, unexpected dependencies and gaps in prior knowledge. These are planning targets, not guaranteed completion dates; the first release is independently useful and must not wait for the later phases.

Still outside the agreed scope unless a future need is explicitly approved: Embedded/ESP32/FreeRTOS, advanced compiler internals, advanced CMake, mandatory sanitizer/profiling study, general-purpose lock-free MPMC structures and memory reclamation, complex design patterns, deep learning, distributed cloud infrastructure and additional database engines. SQLite, React, the scoped SPSC exercise and a single-service cloud deployment are included in M22–M27. Use extra debugging tools when an actual problem warrants them rather than making them separate prerequisite courses.

The MVP and all extensions remain a portfolio and learning project, not a production monitoring platform or exhaustive C++ interview curriculum.
