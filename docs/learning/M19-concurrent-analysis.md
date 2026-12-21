# M19 — Concurrent Log Analysis

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
M18

## Objective
Add an optional concurrent processing path to LogGuard: one thread reads lines and another parses and analyzes
them, connected by a bounded queue. The sequential path stays the default and the correctness reference. This is
the concurrency foundation for M20, M21, L29, L30 and L31, and the first concurrency design decision recorded in an
ADR.

## Learning Topics

### Before Implementation
- The producer-consumer pattern, and what it buys (overlapping I/O with processing) and costs (synchronization, complexity).
- `std::condition_variable` with `std::unique_lock`: `wait` with a predicate, spurious wakeups, lost wakeups, `notify_one` vs. `notify_all`, notifying with or without the lock held.
- A bounded blocking queue: blocking when full (backpressure) and when empty; why an unbounded queue is risky for large inputs.
- Closing a queue: signaling end of input, waking every waiter, and what `pop` returns after closing.
- Moving records between threads: ownership transfer with `std::move`, and no references to producer-owned buffers.
- Error propagation from a worker thread: `std::exception_ptr`, `std::current_exception`, `std::rethrow_exception`, or a status value.
- Clean shutdown: the order of close, drain, join and report, and what happens when the consumer fails first.
- Testing concurrent code: deterministic unit tests for the queue, CTest `TIMEOUT` to catch hangs, repeated runs.

### During Implementation
- Simple timing with `std::chrono::steady_clock`, and why one measurement is not a benchmark.
- Running the tests through the L12 repeat script.

## Practical Task
1. Write a bounded blocking queue with a fixed capacity and close semantics, with unit tests.
2. Add an optional concurrent mode to LogGuard: a producer thread reads lines into the queue, and a consumer thread
   parses and analyzes them. How the mode is selected is your decision; the existing invocation keeps its behavior.
3. Propagate a read failure from the producer so that the program exits with the §1 fatal-error behavior.
4. Compare the concurrent report with the sequential report on several inputs.
5. Record the concurrency design in an ADR.

## Scope Boundaries
- No thread pool, futures or task scheduling (V2).
- No lock-free queue (M21 is a separate exercise; production integration is V3).
- No signal handling (L30). The default sequential path and the §1 contract are unchanged.

## Acceptance Criteria
- [ ] Without the concurrent option, behavior and output are byte-identical to before, and the end-to-end test passes unchanged.
- [ ] The concurrent report equals the sequential report for: an empty file, an all-malformed file, the sample, and a generated file of at least 100,000 lines.
- [ ] The queue has a fixed capacity, and a test with capacity 1 gives correct results.
- [ ] Queue unit tests cover FIFO order, blocking on full and empty, and close waking all waiters.
- [ ] A read failure in the producer leads to a fatal error, both threads stop and are joined, and the exit code is nonzero.
- [ ] Every concurrency test has a CTest timeout, and the tests pass across 100 repeated runs.
- [ ] A simple timing comparison is recorded without claiming a speedup.
- [ ] ADR 0005 records sequential vs. concurrent processing: the queue and its capacity, the shutdown sequence, error propagation, the alternatives and the trade-offs.

## Validation
Run the test suite through the repeat script in Debug and Release, on macOS and in the VM. Run the concurrent mode
on a large generated file and compare the output with the sequential mode using `diff`.

## Engineering Decisions
- Queue capacity, the element type (lines or parsed records), and where parsing happens.
- How a producer error reaches `main`.
- **ADR required:** 0005 — sequential vs. concurrent processing.

## Estimated Effort
- Learning: 3–5 hours
- Implementation: 6–9 hours (split into "bounded queue" and "integration" if needed)
- Testing and documentation (including the ADR): 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
