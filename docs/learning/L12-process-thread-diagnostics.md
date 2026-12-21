# L12 — Process and Thread Diagnostics

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L07, L10, M13

## Objective
Observe the concurrent LogGuard from the outside: its threads, their states, CPU and memory use, and where it
blocks. The result is a set of reproducible observations that explain the M13 timing results and help diagnose a
hang without a debugger.

## Learning Topics

### Before Implementation
- Process and thread states in Linux: R, S, D, Z, T; what each means for a producer blocked on a full queue or a consumer waiting on an empty one.
- `ps` with custom columns (`-o pid,tid,stat,pcpu,rss,wchan,cmd`, `-L` for threads); `top -H` and `htop`.
- `/proc/<pid>/status` (threads, VmRSS, voluntary and involuntary context switches), `/proc/<pid>/task/<tid>/`, `/proc/<pid>/stat` fields for CPU time.
- Context switches: voluntary (blocking) vs. involuntary (preemption), and what each count says about the program.
- CPU time vs. wall time: `/usr/bin/time -v` (user, system, elapsed, maximum resident set size).
- Investigating blocking: `wchan`, `strace -p <pid> -f`, and `gdb -p <pid>` with `thread apply all bt` (needs `ptrace_scope` adjusted or `sudo`).
- Naming threads (`pthread_setname_np`) so they are identifiable in tools, at a basic level.

### During Implementation
- Making observations reproducible: a fixed input file, a fixed queue capacity, the same build type, and recording the commands.

## Practical Task
Run the concurrent LogGuard on a large generated input and record:
1. its threads and their states over time;
2. CPU and memory use (`/usr/bin/time -v`) for the sequential and concurrent paths;
3. voluntary and involuntary context switches for different queue capacities (for example 1, 16, 1024);
4. one blocking investigation: make one side slow (for example a slow pipe as input), and identify which thread
   blocks and where, with `ps`/`wchan` and a stack trace.

Write a short report with the commands and the observations.

## Scope Boundaries
- Diagnostics only; change production code only to fix a real problem found, with a regression test.
- No `perf` profiling or benchmarking methodology (V3).

## Acceptance Criteria
- [ ] The report lists the exact commands, the input, the build type and the VM configuration.
- [ ] Thread states are recorded for both the producer and the consumer, and are explained.
- [ ] CPU time, wall time and maximum RSS are recorded for both paths, from at least three runs each.
- [ ] Context-switch counts for at least three queue capacities are recorded, with an explanation of the trend (or of its absence).
- [ ] The blocking investigation identifies the blocked thread and the blocking call from tool output.
- [ ] Any real problem found is fixed with a regression test, or "none found" is recorded; all tests pass.

## Validation
Re-run the recorded commands from the report and check that the observations reproduce within the reported
variation.

## Engineering Decisions
- None required. If the observations suggest changing the M13 queue capacity default, record that in the M13 ADR
  as a superseding note or a new ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation (observations): 2–3 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
