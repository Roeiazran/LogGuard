# L16 — RAII File Descriptor Management

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
L15, M06

## Objective
Apply the ownership rules from M03 and M06 to an operating-system resource. A move-only owner makes "every
descriptor is closed exactly once" a property of the type instead of a property of every code path. L27, L28 and
L30 reuse it. This milestone also decides how the Linux application is structured, and records the stream vs. POSIX
decision in an ADR.

## Learning Topics

### Before Implementation
**Quick diagnostic (from M06).**
- What does the compiler generate when you declare only a destructor? Which special members are then missing or deprecated?
- Why does `std::move` not move anything by itself?

**Topics.**
- Unique ownership of a non-memory resource: one owner, an invalid state (for example -1), `get()`, `release()`, `reset()`.
- Move-only types: deleted copy constructor and copy assignment; move constructor and move assignment; self-move assignment.
- The Rule of Five vs. the Rule of Zero: why this class needs the five, and why classes that contain it need none.
- `noexcept`: why moves and destructors should be `noexcept`, and how `std::vector` uses `std::move_if_noexcept`.
- `std::exchange` for implementing moves.
- `close` failure: why a destructor can't report it with an exception, and what to do instead (log, or an explicit `close()` that reports).
- Exception safety: the nothrow, strong and basic guarantees, and how RAII gives the basic guarantee.
- `O_CLOEXEC` and descriptor leaks into child processes (used again in L27).
- POSIX error reporting in C++: `std::error_code`, `std::system_error`, `std::generic_category()` vs. returning `errno`; choosing one style for the Linux layer.
- Namespaces for the Linux layer; no `using namespace` in headers.
- Compile-time checks: `static_assert(!std::is_copy_constructible_v<T>)`, `std::is_nothrow_move_constructible_v<T>`.

### During Implementation
- Counting open descriptors through `/proc/self/fd` in a test.
- Checking with `strace` that each descriptor is closed exactly once.

## Practical Task
1. Write a reusable, move-only RAII file-descriptor owner for the Linux layer.
2. Integrate it into the L15 POSIX reader, removing manual `close` calls.
3. Test copying (compile-time), moving, moved-from state, self-move, and closing on error paths.
4. Decide whether a separate Linux application target is justified by the current code (for example a Linux-only
   library plus an executable that reuses the shared core), and establish it if so.
5. Write an ADR comparing stream-based and POSIX-based file I/O.

## Scope Boundaries
- Don't introduce a generic "handle" template for every resource type; one descriptor owner is enough.
- Don't move portable code into the Linux layer, or Linux code into the portable core.
- No processes, pipes or signals yet.

## Acceptance Criteria
- [ ] Copying the owner fails to compile, enforced by a `static_assert` in a test.
- [ ] Move construction and move assignment transfer ownership; the moved-from object owns nothing and closes nothing (tests).
- [ ] Self-move assignment leaves a valid object, and a test covers it.
- [ ] Moves and the destructor are `noexcept`, checked with `static_assert`.
- [ ] Every descriptor is opened with `O_CLOEXEC` and closed exactly once, including when an exception or error path leaves the reader early (tests plus `/proc/self/fd` or `strace`).
- [ ] The POSIX reader uses the owner, and all L15 comparison tests still pass.
- [ ] The portable `logguard` executable and its tests are unchanged on macOS and Linux.
- [ ] ADR 0004 records stream vs. POSIX file I/O: context, alternatives, decision, consequences, and supporting observations from L15.

## Validation
Run the tests in the VM in Debug and Release. Run the POSIX path under `strace -e trace=openat,close` and count
opens and closes. Build on macOS to confirm that nothing Linux-specific leaked into the portable build.

## Engineering Decisions
- Error-reporting style for the Linux layer (exceptions with `std::system_error` vs. error codes).
- Whether to establish the Linux application target now, and its name (`logguard_linux` is the conceptual name;
  adapt it to the existing target names).
- **ADR required:** 0004 — stream-based vs. POSIX-based file I/O.

## Estimated Effort
- Learning: 3–4 hours
- Implementation: 3–5 hours
- Testing and documentation (including the ADR): 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
