# L17 — Linux Debugging Fundamentals

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L16

## Objective
Build a repeatable way to investigate failures instead of guessing. Each investigation follows the same record:
symptom, hypothesis, tool, evidence, cause, fix. The concurrency milestones that follow depend on these tools,
and L31 and L32 extend them.

## Learning Topics

### Before Implementation
**Quick diagnostic (from M08).**
- How do you reproduce a bug reliably before trying to fix it?
- What is the difference between a crash, a hang and a wrong result, from the tool's point of view?

**Topics.**
- Debug builds for debugging: `-g`, `-O0`, and why optimized builds hide variables and reorder code.
- GDB basics: `run` with arguments, `break` (file:line, function), `next`, `step`, `finish`, `continue`, `print`, `display`, `info locals`, `bt`, `frame`, `up`/`down`.
- GDB for crashes: running until `SIGSEGV`, reading the backtrace, inspecting the faulting frame; watchpoints (`watch`) for a changing value.
- `strace`: following system calls (`-e trace=…`, `-f`, `-o`), reading return values and `errno`, timing (`-T`), summaries (`-c`).
- Valgrind Memcheck: invalid reads and writes, use of uninitialized values, "definitely lost" vs. "still reachable", `--leak-check=full`, why it is slow.
- `/proc/<pid>`: `fd/`, `status`, `maps`, `cmdline`; finding a process with `pgrep`.
- `lsof -p <pid>` for open files, and how it complements `/proc/<pid>/fd`.
- Basic process inspection: `ps -o pid,ppid,stat,cmd`, process states (R, S, D, Z).

### During Implementation
- Writing a diagnosis record for each case.
- Recognizing when a tool's result is inconclusive.

## Practical Task
Investigate at least three practical problems in LogGuard or in isolated exercise programs:
1. A crash (for example a null or dangling pointer) diagnosed with GDB from the backtrace to the faulting line.
2. A memory error (invalid read/write or leak) diagnosed with Valgrind.
3. A descriptor or resource leak diagnosed with `/proc/<pid>/fd`, `lsof` or `strace`.

For each, identify the cause, correct it, and write a diagnosis record. Put deliberately broken code only in
isolated exercises or temporary branches.

## Scope Boundaries
- No sanitizers (L32) and no thread diagnostics (L31).
- No core-dump configuration (V3 covers advanced GDB and core dumps).
- No deliberate defects remain in production code.

## Acceptance Criteria
- [ ] The crash case: GDB shows the faulting line and the backtrace; the record names the cause and the fix.
- [ ] The memory-error case: Valgrind reports the error with a stack trace; after the fix, Valgrind reports no errors for that program.
- [ ] The leak case: the descriptor count grows before the fix and stays constant after it, shown by `/proc/<pid>/fd` or `lsof` output.
- [ ] Valgrind on the real `logguard` with `sample.log` reports no errors and no definitely lost bytes, or each finding is fixed with a regression test.
- [ ] Each investigation is documented (symptom, hypothesis, tool, evidence, cause, fix) in the README's troubleshooting section or a notes file.
- [ ] No deliberate defect remains in production code, and all tests pass.

## Validation
Re-run each investigation from its record on a clean build, and confirm that the evidence matches and that the fix
holds.

## Engineering Decisions
- Where diagnosis records live (README section or a separate notes file). No ADR.

## Estimated Effort
- Learning: 3–4 hours
- Implementation (investigations and fixes): 3–5 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
