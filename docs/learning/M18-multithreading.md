# M18 — Multithreading Fundamentals

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Practical Exercise (E)

## Prerequisites
M06, M07, L12

## Objective
Learn to run work on several threads safely before changing LogGuard's pipeline in M19. The exercise processes two
independent log inputs concurrently and merges the results, so a correct answer is easy to check against the
sequential analyzer.

## Learning Topics

### Before Implementation
**Quick diagnostic (parallel computing).**
- What do threads of one process share, and what does each thread have of its own?
- What is the difference between a data race and a race condition?

**Topics.**
- `std::thread`: starting a thread with a function or lambda, passing arguments by value, `std::ref` and its lifetime risk.
- Thread lifetime: `join`, `detach`, `joinable`; why destroying a joinable `std::thread` calls `std::terminate`; an exception thrown before `join`.
- `std::jthread` (C++20): automatic joining, and a first look at `std::stop_token`.
- Shared state: which data is shared, which is per-thread, and merging per-thread results after joining (no locking needed).
- Data races as undefined behavior.
- `std::mutex`, `std::lock_guard`, `std::unique_lock`, `std::scoped_lock`; critical sections; why holding a lock during I/O is costly.
- Deadlock: the four conditions, lock-order inversion, consistent ordering, and `std::scoped_lock` for several mutexes.
- Thread-safe ownership: who owns each object, and making sure no thread outlives the data it references.

### During Implementation
- Nondeterminism: why one successful run proves little; using the L12 repeat script.
- Observing threads with `ps -L` or `top -H` in the VM (L31 goes deeper).

## Practical Task
In `exercises/`, write a program that:
1. Analyzes two independent log inputs on two threads, reusing the existing parser and analyzer.
2. Merges the two results into one report.
3. Compares the merged report with a sequential run over the same inputs.

Add a second, small part that uses a shared counter: first without synchronization (to observe the race), then
with a mutex. Then reproduce a two-mutex deadlock and fix it with consistent ordering or `std::scoped_lock`.

## Scope Boundaries
- No changes to the production pipeline (M19 does that).
- No condition variables (M19), atomics (M20) or pthreads (L29).
- The racy version stays in the exercise only, clearly marked.

## Acceptance Criteria
- [ ] Every thread is joined or is a `std::jthread`; no thread is detached.
- [ ] Across at least 100 runs with the repeat script, the merged report equals the sequential reference.
- [ ] The mutex-protected counter gives the expected total across 100 runs; the unsynchronized version is shown to give wrong totals (or the attempt is recorded if the race doesn't appear).
- [ ] The deadlock is reproduced (the program hangs, shown with a timeout) and the fixed version never hangs across 100 runs.
- [ ] Each synchronization choice is explained in a code comment.
- [ ] The CLI and all existing tests still pass.

## Validation
Run the exercise through the L12 repeat script with `timeout`, in Debug and Release, in the VM and on macOS.

## Engineering Decisions
- Per-thread results merged after joining vs. a shared, locked result. Explain the choice in a comment; no ADR.

## Estimated Effort
- Learning: 3–5 hours
- Implementation: 3–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
