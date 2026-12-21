# L28 — Pipes and Redirection

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Project Feature (P)

## Prerequisites
L15, L16, L27

## Objective
Let the Linux application analyze standard input, so LogGuard fits into shell pipelines
(`cat sample.log | logguard-linux -`, `journalctl … | logguard-linux -`). Standard input can be a pipe, a
terminal or a redirected file, and the POSIX reader from L15 must handle all three.

## Learning Topics

### Before Implementation
- Standard streams: descriptors 0, 1 and 2; how the shell sets them up for `<`, `>`, `2>`, `|`.
- `pipe`: the read and write ends, the kernel buffer and its capacity, blocking reads and writes.
- End of file on a pipe: `read` returns 0 only after every write end is closed, and why a forgotten write end means the reader never finishes.
- `dup2`: replacing a standard descriptor in a child before `exec`; closing unused ends after `dup2`.
- `SIGPIPE` and `EPIPE` when writing to a pipe whose reader has exited (handled deliberately in L30).
- Pipes vs. regular files for the reader: no `lseek` (`ESPIPE`), reads that return less than requested, and unbounded input length.
- Detecting the input kind: `isatty`, `fstat` and `S_ISFIFO`/`S_ISREG` (when it matters).
- The `-` convention for standard input in command-line tools.

### During Implementation
- `man 7 pipe`, `man 2 dup2`.
- Testing with `printf`, `cat`, here-documents and slow writers (`(echo a; sleep 1; echo b) | …`).

## Practical Task
1. Add standard-input analysis to the Linux application, reusing the L15/L16 POSIX reader on descriptor 0. The
   exact syntax is your decision; `-` is the common convention.
2. Write end-to-end tests that pipe input into the application and compare the result with the file-based run.
3. Extend the L27 launcher exercise to capture a child's standard output through a pipe with `dup2`.

## Scope Boundaries
- The portable `logguard` and its §1 contract stay unchanged.
- No signal handling yet (L30); no live monitoring or `inotify` (V2).
- No network input.

## Acceptance Criteria
- [ ] Piping `sample.log` into the Linux application produces output identical to the file-based run (end-to-end test).
- [ ] Empty standard input produces the zero report and exit code 0.
- [ ] Input delivered slowly, in partial chunks, produces the same result as the same input delivered at once.
- [ ] Redirected input (`< sample.log`) produces the same result as the pipe.
- [ ] The launcher captures a child's output through a pipe, closes unused ends, and never deadlocks on a child that writes more than the pipe buffer (tested with large output).
- [ ] No descriptor leaks in the application or the launcher (`/proc/<pid>/fd`).
- [ ] All existing tests pass, and the macOS build is unaffected.

## Validation
Run the end-to-end tests in the VM through the L12 script. Repeat the slow-writer test several times. Check the
launcher with a child that produces several megabytes of output.

## Engineering Decisions
- The command-line syntax for standard input in the Linux application. Record it in the README; no ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation: 3–5 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
