# M23 — Lock-Free SPSC Queue

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Practical Exercise (E)

## Prerequisites
M22

## Objective
Apply M22 to a real data structure: a bounded single-producer/single-consumer ring buffer synchronized only with
atomic indices. It has the same shape as LogGuard's reader-to-analyzer pipeline, so it is directly comparable
with the M13 mutex-based queue. Production integration is deferred to V3.

## Learning Topics

### Before Implementation
- Fixed-capacity ring buffers: storage, head and tail indices, wraparound with modulo or a power-of-two mask.
- Distinguishing full from empty: one empty slot vs. separate counters, and the effect on usable capacity.
- The SPSC constraint: only the producer writes the tail, only the consumer writes the head, and why this removes the need for CAS.
- Acquire and release on the indices: the producer's release store after writing a slot, the consumer's acquire load before reading it, and the reverse direction for freeing slots.
- Data lifetime in slots: constructing and destroying elements, or restricting the exercise to simple value types.
- Lock-free progress: what lock-free means for this queue, and why "no mutex" doesn't mean "faster".
- False sharing between the head and tail indices, and `alignas(64)` or `std::hardware_destructive_interference_size` (where supported).
- Stress testing: sequence-numbered values, and why a passing stress test doesn't prove correctness.
- Fair, self-contained timing: Release builds, warm-up, repeated runs, the same workload for both queues, and reporting the median.

### During Implementation
- Running the stress test many times, in the VM (ARM64's weaker ordering exposes mistakes).
- Recording measurements honestly, including "no measurable difference".

## Practical Task
In `exercises/`, implement a bounded SPSC ring buffer for simple values, with fixed storage and no dynamic
allocation in push or pop. Test it, stress it with one producer and one consumer, and compare it with a
mutex-based equivalent (the M13 queue or a minimal one) using a small self-contained timing harness.

## Scope Boundaries
- No integration into the production pipeline (V3).
- No MPMC queue, memory reclamation, ABA handling or custom allocators.
- No dependency on the V3 benchmarking tools; the comparison is a small standalone program.

## Acceptance Criteria
- [ ] The capacity is fixed, and push and pop perform no dynamic allocation.
- [ ] Unit tests cover pop on empty, push on full, wraparound order, and the capacity edge.
- [ ] Stress test: the producer pushes at least 1,000,000 sequential values, and the consumer receives each exactly once and in order, across at least 20 repeated runs in the VM.
- [ ] Each atomic operation has a comment justifying its memory order.
- [ ] The comparison with the mutex-based queue documents the method (build type, runs, median) and the results, without a guaranteed-speedup claim.
- [ ] Whether the index atomics are lock-free is recorded for macOS and the VM.
- [ ] The production queue is unchanged, and all existing tests pass.

## Validation
Run the unit and stress tests through the repeat script in Release and Debug in the VM. Run the comparison at least
five times and check that the reported spread supports the conclusion.

## Engineering Decisions
- How full and empty are distinguished, and whether the capacity must be a power of two. Explain in comments; no
  ADR, because nothing changes in production.

## Estimated Effort
- Learning: 3–5 hours
- Implementation: 4–6 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
