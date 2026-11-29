# M23 — Lock-free data structures: bounded SPSC queue

**Status:** Not started
**Estimated duration:** 1–2 days (split into "theory" and "implementation" if needed)

## Learning topics
Prerequisite: M22.

### Before implementation
- Fixed-capacity ring buffers: producer and consumer indices, wraparound, distinguishing full from empty.
- Single-producer/single-consumer (SPSC) constraints and why they simplify synchronization.
- Acquire/release synchronization of the indices; the lifetime of data in slots; lock-free progress.
- Concurrency stress tests, and why stress tests alone cannot prove correctness.
- Fair timing comparisons: Release builds, warm-up, repeated runs, identical workloads.

### During implementation
- Recording measurements honestly, without claiming a speedup or production-grade correctness.

## Implementation task
As an exercise, build a small SPSC ring buffer for simple values, and test it independently. Use fixed storage,
with no dynamic allocation in push or pop. No MPMC, memory-reclamation schemes, ABA solutions or custom
allocators. Compare it with a mutex-based equivalent. Keep the existing bounded blocking queue as the default.
Integrating the SPSC path into LogGuard is optional, requires the developer's explicit approval, and must preserve
the ownership, shutdown and backpressure contracts.

## Acceptance criteria
- [ ] The capacity is fixed, and push and pop perform no dynamic allocation.
- [ ] Unit tests cover: pop on empty, push on full, wraparound order, and the capacity edge.
- [ ] Stress test: a producer pushes at least 1,000,000 sequential values; the consumer receives each exactly once, in order, across repeated runs.
- [ ] A comparison with the mutex-based queue is documented (method and results), without a guaranteed-speedup claim.
- [ ] Whether the underlying atomics are lock-free on the tested platform is recorded.
- [ ] In review, the developer explains why the memory orders are correct under SPSC assumptions.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
