# L30 — Signals and Graceful Shutdown

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Project Feature (P)

## Prerequisites
L28, M19

## Objective
Make the Linux application stop cleanly when it is interrupted during active input, for example `Ctrl+C` on a
long pipe. It finishes the work already accepted, prints the final report, releases every resource and exits with
a documented code. This applies to the sequential path and to the M19 concurrent path.

## Learning Topics

### Before Implementation
- Signals: what they are, default dispositions, and which can't be caught (`SIGKILL`, `SIGSTOP`).
- `SIGINT`, `SIGTERM`, `SIGPIPE`: who sends them and when.
- `sigaction` vs. `signal`: the `sa_handler` field, `sa_mask`, `SA_RESTART`, and why `sigaction` is preferred.
- Async-signal safety: the short list of functions a handler may call; why `std::cout`, `malloc`, mutexes and exceptions are forbidden in a handler.
- Communicating from a handler: a `volatile std::sig_atomic_t` flag or a lock-free `std::atomic` flag; the self-pipe trick; `signalfd` as a Linux alternative.
- Interrupted system calls: `EINTR`, how `SA_RESTART` changes it, and choosing whether a blocking `read` on a pipe should be interrupted.
- Signals and threads: any thread may receive a process-directed signal; `pthread_sigmask` to block signals in worker threads, and a dedicated thread or the main thread to handle them.
- The shutdown sequence: stop reading, close the queue, drain accepted records, join threads, print the report, release resources, exit.
- `SIGPIPE`: ignoring it and handling `EPIPE` instead, or keeping the default; documenting the choice.
- The conventional exit status for termination by a signal (128 + signal number) vs. a normal exit after handling it.

### During Implementation
- Sending signals with `kill`, `pkill` and `Ctrl+C`; observing them with `strace -e trace=signal`.
- Writing a scripted test that starts the application on a slow pipe, sends a signal and checks the output and exit code.

## Practical Task
Add graceful shutdown on `SIGINT` and `SIGTERM` to the Linux application, for standard-input and file analysis and
for the M19 concurrent path. Handle `SIGPIPE` deliberately. Add automated shutdown tests.

## Scope Boundaries
- No live monitoring, `inotify` or timers (V2).
- No changes to the portable application's behavior.
- No daemonization or systemd (V2).

## Acceptance Criteria
- [ ] `SIGTERM` or `SIGINT` sent while the application reads from an open pipe produces the final report for the lines already read and the documented exit code (scripted test).
- [ ] A test with a known prefix shows no lost and no duplicated lines among those read before the signal.
- [ ] The handler performs only async-signal-safe operations, and a comment lists them.
- [ ] On the concurrent path, both threads stop and are joined, and no record accepted into the queue is lost (test).
- [ ] Writing the report to a closed pipe (`| head -1`) doesn't crash with an unhandled `SIGPIPE`, and the behavior is documented.
- [ ] A second signal during shutdown has documented behavior.
- [ ] Shutdown tests pass across 50 repeated runs, and all existing tests pass.

## Validation
Run the scripted shutdown tests through the repeat script in the VM, on both paths. Use `strace -f -e
trace=signal,read,close` once to confirm the sequence.

## Engineering Decisions
- How the handler communicates with the main loop (flag, self-pipe or `signalfd`), and which thread handles
  signals. Record the choice in the README or code comments; write an ADR only if it changes the M19 threading
  design recorded in ADR 0005.

## Estimated Effort
- Learning: 3–5 hours
- Implementation: 4–6 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
