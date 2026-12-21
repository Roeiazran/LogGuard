# L29 — POSIX Threads

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Practical Exercise (E)

## Prerequisites
M18, M19

## Objective
See what `std::thread`, `std::mutex` and `std::condition_variable` are built on, by reimplementing the M18
two-input exercise with pthreads. The comparison shows what the C++ standard library adds (RAII, type safety,
exceptions) and what the C API exposes (attributes, error codes).

## Learning Topics

### Before Implementation
- `pthread_create` and `pthread_join`: the `void* (*)(void*)` start routine, passing arguments through a pointer, returning results, and argument lifetime.
- Error reporting: pthread functions return an error number instead of setting `errno`.
- `pthread_mutex_t`: static initialization vs. `pthread_mutex_init`/`pthread_mutex_destroy`, lock and unlock, and why there is no RAII.
- `pthread_cond_t`: `pthread_cond_wait` with a predicate loop, `pthread_cond_signal` vs. `pthread_cond_broadcast`, spurious wakeups.
- Thread attributes at a basic level: detached state and stack size.
- How the C++ standard library maps to pthreads on Linux (`native_handle`), and linking (`-pthread`, `Threads::Threads` in CMake).
- Thread scheduling fundamentals: the Linux scheduler treats threads as tasks; time slices, preemption, and why thread order is unpredictable.

### During Implementation
- `man 3 pthread_create`, `man 3 pthread_cond_wait`.
- Observing both versions with `ps -L` (L31 goes deeper).

## Practical Task
In `exercises/`, reimplement the M18 two-input exercise with pthreads: two threads analyze two inputs with the
existing parser and analyzer, and the results are merged. Add a small pthread condition-variable hand-off. Compare
the two implementations in a short note: lines of code, error handling, cleanup on early return, and safety.

## Scope Boundaries
- Don't rewrite the production concurrency (M19) with pthreads.
- No thread pools, scheduling policies or CPU affinity (V3).

## Acceptance Criteria
- [ ] The pthread version's merged report equals the sequential reference across at least 100 repeated runs.
- [ ] Every pthread call's return value is checked, and errors are reported with their error text.
- [ ] Every created thread is joined, and every mutex and condition variable is destroyed.
- [ ] The condition-variable wait uses a predicate loop, and the hand-off never hangs across 100 runs (with a timeout).
- [ ] The comparison note records concrete differences between the two implementations.
- [ ] The CMake target links the thread library portably (`Threads::Threads`), and all existing tests pass.

## Validation
Run both versions through the repeat script with `timeout` in the VM, and compare their outputs and their thread
counts with `ps -L`.

## Engineering Decisions
- None that affect LogGuard's design. Record the comparison in the exercise notes.

## Estimated Effort
- Learning: 2–4 hours
- Implementation: 2–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
