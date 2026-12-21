# L27 — Processes

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Practical Exercise (E)

## Prerequisites
L16

## Objective
Learn how Linux creates, runs and cleans up processes by building a small launcher that runs LogGuard as a child
process and reports how it finished. Exit statuses are part of LogGuard's contract (§1), and pipes (L28) build
directly on this milestone.

## Learning Topics

### Before Implementation
**Quick diagnostic (operating systems).**
- What does `fork` return in the parent and in the child?
- What is a zombie process, and who removes it?

**Topics.**
- `fork`: copying the address space (copy-on-write), the return values, and what the child inherits (descriptors, environment, signal dispositions, working directory).
- The `exec` family: `execv`, `execvp`, `execve`; argument vectors ending in `nullptr`; what `exec` replaces and what it keeps (descriptors without `FD_CLOEXEC`).
- Why the child must call `_exit` (not `exit` or return) when `exec` fails.
- `waitpid`: blocking vs. `WNOHANG`, and the status macros `WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`, `WTERMSIG`.
- Zombies and orphans; reparenting to `init` or a subreaper.
- Descriptor inheritance: why `O_CLOEXEC` from L16 matters, and checking a child's descriptors in `/proc/<pid>/fd`.
- `posix_spawn` as an alternative, at a conceptual level.
- Process inspection: `ps -ef --forest`, `ps -o pid,ppid,stat,cmd`.

### During Implementation
- `strace -f` to follow the child.
- `man 2 fork`, `man 3 exec`, `man 2 waitpid`.

## Practical Task
In `exercises/`, write a small launcher that starts LogGuard (or any command) as a child process with given
arguments, waits for it, and reports whether it exited normally (with its exit code) or was killed by a signal.
Use the L16 descriptor owner where the launcher opens descriptors.

## Scope Boundaries
- No pipes or output capture (L28), no signal handling in LogGuard (L30).
- No changes to the production application.

## Acceptance Criteria
- [ ] The launcher reports exit code 0 for a successful LogGuard run, exit code 1 for a missing file, and the usage-error code for invalid arguments, matching §1.
- [ ] It reports death by signal correctly (tested by killing a long-running child with `SIGKILL` and `SIGTERM`).
- [ ] A command that doesn't exist makes the child report the `exec` failure and `_exit` with a documented code; the launcher reports it.
- [ ] No zombie remains after the launcher finishes (checked with `ps`).
- [ ] The child inherits no unintended descriptors (checked through `/proc/<pid>/fd` of a sleeping child).
- [ ] All existing tests pass.

## Validation
Run the launcher on the documented cases in the VM, with `strace -f` once, and check `ps` for zombies while the
launcher waits and after it exits.

## Engineering Decisions
- `fork` + `exec` vs. `posix_spawn` for this use. Explain in a comment; no ADR.

## Estimated Effort
- Learning: 2–4 hours
- Implementation: 2–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
