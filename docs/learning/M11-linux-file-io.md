# M11 — Linux systems programming: file I/O

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M10.

### Before implementation
- Linux shell basics: absolute vs. relative paths, navigating and inspecting files, file permissions (`rwx`, `chmod`), processes, and exit status (`$?`).
- Options for a Linux environment on a macOS machine (native Linux machine or a virtual machine); Docker is introduced later, in M14.
- POSIX file descriptors: `open`, `read`, `close`; return values; `errno` with `strerror`/`perror`.
- Partial reads (`read` returning fewer bytes than requested), end of file (`read` returns 0), and reading in a loop.
- File-descriptor lifetime and cleanup on every path; comparison with C++ streams (buffering, error reporting, RAII).

### During implementation
- Installing the compiler and CMake with the distribution's package manager.
- Reading manual pages (`man 2 read`, `man 2 open`).

## Implementation task
Build and run LogGuard in a Linux environment (native Linux, or a VM if needed). Write a small standalone POSIX
file-reading exercise in `exercises/` with correct cleanup, and compare its behavior with the existing stream
reader. Keep the production reader unchanged unless a concrete improvement is justified.

## Acceptance criteria
- [ ] The Linux environment (distribution, version, how it was created) and the Linux build commands are recorded in the README.
- [ ] On Linux, the LogGuard build and all `ctest` tests pass.
- [ ] The exercise reads with `open`/`read`/`close` in a loop until `read` returns 0. Its total byte count matches `wc -c` for an empty file, the sample, and a larger file.
- [ ] The exercise reports a nonexistent file and a permission-denied file using `errno`, and exits nonzero.
- [ ] Every opened file descriptor is closed on every path, including error paths.
- [ ] The production reader is unchanged, or the change is justified in the commit message.
- [ ] In review, the developer explains what a file descriptor is and how partial reads are handled.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
