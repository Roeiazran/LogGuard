# L15 — POSIX File I/O

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
L13, M03, M08

## Objective
Build LogGuard's first Linux-specific component: a log reader based on POSIX system calls instead of C++ streams.
It produces the same lines as the existing stream reader, so the shared parser and analyzer can be reused
unchanged. It is the base for the RAII descriptor owner (L16), standard-input analysis (L28) and signal handling
(L30). This milestone carries the learning objectives of the original M11.

## Learning Topics

### Before Implementation
**Quick diagnostic (operating systems).**
- What happens, step by step, when a user program calls `read`?
- What is a file descriptor, and what do descriptors 0, 1 and 2 refer to?

**Topics.**
- User space and kernel space; system calls as the boundary; the cost of a system call compared with a function call.
- File descriptors: the per-process descriptor table, the open file description, and the inode; what `open` returns.
- `open` flags (`O_RDONLY`, `O_CLOEXEC`) and why `O_CLOEXEC` should be the default; `close` and why its return value matters.
- `read`: return values (positive count, 0 at end of file, -1 with `errno`), partial reads, reading in a loop until 0.
- `lseek`: the file offset, `SEEK_SET`/`SEEK_CUR`/`SEEK_END`, and why it fails on pipes (`ESPIPE`), which matters in L28.
- `errno`: when it is meaningful (only after a failure), `strerror`, `perror`, thread-local `errno`; common values (`ENOENT`, `EACCES`, `EISDIR`, `EINTR`).
- Interrupted system calls: `EINTR` and retrying; why a regular-file `read` rarely returns `EINTR` but pipes and terminals can.
- Buffer management: a fixed-size buffer, choosing a size, `ssize_t` vs. `std::size_t`, and converting between them with named casts.
- Byte-to-line conversion: finding `'\n'`, keeping a partial line across reads, a last line without `'\n'`, a maximum line length and a policy for longer lines.
- Comparison with C++ streams: user-space buffering, error reporting through stream state vs. `errno`, and how `std::getline` handles the same edge cases.

### During Implementation
- `strace -e trace=openat,read,close` to watch both readers' system calls and buffer sizes.
- `man 2 open`, `man 2 read`, `man 3 errno`.

## Practical Task
Implement a POSIX-based log reader that turns a file into the same sequence of lines as the existing stream reader,
and feeds them to the existing parser and analyzer.
- It must be built only on Linux and must not be part of the portable code. Whether it is reachable through a
  Linux-only executable or a Linux-only command-line option is your decision; L16 decides whether a separate Linux
  application target is justified.
- Close every descriptor on every path from the start, even before the L16 RAII owner exists.
- Write tests that compare its output with the stream reader on the same inputs.

## Scope Boundaries
- The portable `logguard` executable, its CLI contract (§1) and its stream reader stay unchanged, and the macOS build is unaffected.
- No RAII descriptor class yet (L16), no standard input (L28), no signal handling (L30).
- No `mmap`, `inotify` or non-blocking I/O.

## Acceptance Criteria
- [ ] On Linux, the POSIX reader produces the same report as the stream reader for: the sample, an empty file, a file without a final newline, a file whose lines span the buffer boundary, and a generated file of at least 1,000,000 lines.
- [ ] Lines longer than the maximum length follow a documented policy, covered by a test.
- [ ] A missing file and a permission-denied file (tested as a normal user) produce an error message containing the `errno` text and exit with code 1, matching the §1 fatal-error rule.
- [ ] A directory path is reported as an error (`EISDIR`), and the behavior is documented.
- [ ] Every opened descriptor is closed exactly once on every path, checked with `strace` or `/proc/<pid>/fd`.
- [ ] A `read` loop handles partial reads and `EINTR`, and a comment explains how.
- [ ] Only named casts are used, and the Linux-only code is excluded from the macOS build.
- [ ] The macOS and Linux builds of the portable `logguard` pass all existing tests unchanged.

## Validation
Run the comparison tests in the VM in Debug and Release with the L12 script. Compare `strace` output for the two
readers on the same file. Build on macOS to confirm that the Linux-only code is excluded.

## Engineering Decisions
- Where the shared analysis loop lives, so that two readers don't duplicate it. Today the stream loop is inside
  `src/cli.cpp`; extracting a reusable piece is a real design decision. Keep the change minimal.
- How the Linux reader is reached (separate executable or option).
- The over-long-line policy.
These feed the ADR written in L16.

## Estimated Effort
- Learning: 3–4 hours
- Implementation: 4–6 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
