# M12 — Multithreading fundamentals

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M06, M07, M11.

### Before implementation
- Processes vs. threads; what threads share and what they don't.
- `std::thread`: starting a thread, passing arguments (by value, `std::ref`), `join` vs. `detach`; why destroying a joinable `std::thread` calls `std::terminate`; `std::jthread` (C++20) and automatic joining.
- Shared state, data races and race conditions.
- `std::mutex`, `std::lock_guard`, `std::scoped_lock`; deadlock and consistent lock ordering.
- Independent work with per-thread results that are merged after joining.

### During implementation
- Nondeterministic behavior and why one successful run proves little; repeating runs with a script.

## Implementation task
Write a small standalone exercise in `exercises/` that processes two independent inputs concurrently and merges
their results. Keep the sequential CLI working.

## Acceptance criteria
- [ ] Two inputs are processed by two threads, and the results are merged into one report.
- [ ] Every thread is joined (or is a `std::jthread`); no thread is detached.
- [ ] Across at least 100 scripted repeated runs, the merged counts equal a sequential reference.
- [ ] Any shared mutable state is protected; the synchronization choice is explained in a code comment.
- [ ] The CLI and all `ctest` tests still pass.
- [ ] In review, the developer explains a race condition and the chosen synchronization.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
