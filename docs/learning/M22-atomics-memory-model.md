# M22 — Atomics and Memory Model

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Practical Exercise (E)

## Prerequisites
M12, M13

## Objective
Understand what a mutex guarantees and what an atomic guarantees, through exercises whose results prove or
disprove the reasoning. This is the direct preparation for the lock-free SPSC queue in M23.

## Learning Topics

### Before Implementation
**Quick diagnostic (computer architecture).**
- Why can a CPU or compiler reorder memory operations, and why is that invisible to a single thread?
- What is a cache line, and what does cache coherence guarantee?

**Topics.**
- Data races as undefined behavior; atomic vs. non-atomic access; why `volatile` doesn't synchronize.
- `std::atomic<T>` operations: `load`, `store`, `exchange`, `fetch_add`, `fetch_sub`, `compare_exchange_weak` and `compare_exchange_strong`; read-modify-write operations.
- Compound operations: why check-then-act on an atomic isn't thread-safe; the compare-and-swap (CAS) loop; spurious failure of `compare_exchange_weak`.
- Happens-before and synchronizes-with; visibility vs. atomicity.
- Memory orders: `seq_cst` (the default), `acquire`/`release`, `relaxed`; when each one is sufficient, and why `relaxed` is enough for a simple statistics counter but not for publication.
- Publication: a release store of a flag after writing data, and an acquire load before reading it.
- Progress guarantees: blocking, lock-free, wait-free; `is_lock_free` and `is_always_lock_free`; platform-dependent results (ARM64 vs. x86-64).
- Why ARM64's weaker memory model makes ordering bugs more likely to appear than on x86-64.

### During Implementation
- Running each exercise many times with the repeat script, in Release.
- Recording `is_lock_free` results on macOS and in the VM.

## Practical Task
In `exercises/`, write small exercises:
1. A mutex-protected counter and an atomic counter, incremented by several threads.
2. A compound operation on an atomic that isn't thread-safe (for example "increment only if below a limit"), then
   the corrected version with a CAS loop.
3. A release/acquire publication example: one thread prepares data and publishes a flag; another waits for the
   flag and reads the data.

## Scope Boundaries
- Don't modify the production queue from M13.
- No lock-free data structure yet (M23).
- No performance claims; timing is not the goal here.

## Acceptance Criteria
- [ ] With at least two threads, both counters give the expected total across at least 100 repeated runs.
- [ ] The broken compound operation is shown to violate its invariant (or the attempt is recorded), and the CAS version keeps it across 100 runs.
- [ ] The publication example uses a release store and an acquire load, with a comment justifying each memory order.
- [ ] One comment explains why `relaxed` would break the publication example.
- [ ] The `is_lock_free` results for the atomic types used are recorded for macOS and the VM.
- [ ] The production queue is unchanged, and all existing tests pass.

## Validation
Run every exercise through the repeat script in Release, in the VM and on macOS. Re-read each memory-order comment
and check that it names the happens-before relationship it relies on.

## Engineering Decisions
- Choosing the weakest correct memory order vs. `seq_cst` everywhere. Explain in comments; no ADR.

## Estimated Effort
- Learning: 4–6 hours
- Implementation: 3–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
