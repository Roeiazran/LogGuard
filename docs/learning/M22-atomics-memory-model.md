# M22 — Atomics and the C++ memory model

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M12, M13.

### Before implementation
- Data races as undefined behavior; atomic vs. non-atomic access.
- `std::atomic` operations: `load`, `store`, `fetch_add`, `exchange`, `compare_exchange_weak`/`compare_exchange_strong`; read-modify-write operations.
- Happens-before and synchronizes-with relationships; visibility vs. atomicity.
- Memory orders: `seq_cst`, `acquire`/`release`, `relaxed`; when each one is sufficient.
- Progress guarantees: blocking, lock-free, wait-free; `is_lock_free` and `is_always_lock_free`; platform-dependent guarantees.

### During implementation
- Why a compound operation (check-then-act) on an atomic is not automatically thread-safe.

## Implementation task
Write small standalone exercises in `exercises/`:
- A mutex-protected counter compared with an atomic counter.
- A safe acquire/release publication example.

Keep the production queue unchanged.

## Acceptance criteria
- [ ] With at least two threads, both counters give the expected total across at least 100 scripted repeated runs.
- [ ] One exercise shows a compound operation on an atomic that is not thread-safe, then corrects it (CAS loop or mutex).
- [ ] The publication example uses a release store and an acquire load, with a comment justifying each memory order.
- [ ] The `is_lock_free` results for the atomic types used are recorded for the tested platform.
- [ ] The production queue is unchanged, and all existing tests pass.
- [ ] In review, the developer explains why an atomic counter does not make compound operations thread-safe.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
