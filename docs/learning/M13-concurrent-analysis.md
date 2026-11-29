# M13 — Concurrent log analysis

**Status:** Not started
**Estimated duration:** 1–2 days (split into "bounded queue" and "integration" if needed)

## Learning topics
Prerequisite: M12.

### Before implementation
- The producer-consumer pattern.
- `std::condition_variable`: `wait` with a predicate, spurious wakeups, `notify_one` vs. `notify_all`.
- Bounded blocking queues: blocking when full or empty, backpressure, why an unbounded queue is risky.
- Signaling end of input (closing the queue) and orderly shutdown of both threads.
- Transferring ownership of records between threads by moving them into the queue.

### During implementation
- Propagating a fatal read failure from the producer thread to the main thread.
- Simple timing with `std::chrono::steady_clock`, and why one measurement is not a benchmark.
- Test timeouts in CTest (the `TIMEOUT` property) to catch hangs.

## Implementation task
Add an optional concurrent reader/analyzer path that uses a bounded queue with one producer and one consumer.
Keep the sequential path as the default and as a reference. Do not add a thread pool or a lock-free structure.
How the user selects the mode is your decision; the existing invocation must keep its behavior.

## Acceptance criteria
- [ ] Without the concurrent option, behavior and output are unchanged.
- [ ] The concurrent report is identical to the sequential report for: an empty file, an all-malformed file, the sample, and a generated file of at least 100,000 lines.
- [ ] The queue has a fixed capacity. A test with capacity 1 still produces correct results.
- [ ] No record is dropped or duplicated (the totals match the sequential run).
- [ ] A read failure in the producer leads to a fatal error, both threads stop, and the exit code is nonzero.
- [ ] Every concurrency test finishes under a CTest timeout (no hangs).
- [ ] A simple timing comparison is recorded without claiming a speedup.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
