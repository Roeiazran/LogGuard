# L12 — Bash and Build Automation

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L11

## Objective
Replace repeated manual build commands with small, reliable scripts. The later milestones depend on them: clean
Debug and Release builds before every review, and a repeat script for the concurrency tests in M18, M19, M20 and
M21. A script that hides a failure is worse than no script, so error propagation is the core of this milestone.

## Learning Topics

### Before Implementation
**Quick diagnostic.**
- What does `cmd1 | cmd2` return as its exit status by default, and what does `pipefail` change?
- What is the difference between `"$@"`, `$@` and `"$*"`?
- What happens to `cd build && make` when `cd` fails?

**Topics.**
- Script structure: the shebang (`#!/usr/bin/env bash`), the execute bit, running with `bash script.sh` vs. `./script.sh`.
- Variables and quoting: single vs. double quotes, word splitting, globbing, why unquoted variables break on paths with spaces, `${var:-default}`.
- Arguments: `$0`, `$1`…, `$#`, `"$@"`, `shift`; validating arguments and printing a usage message to stderr.
- Functions: definition, local variables (`local`), return status vs. output.
- Exit codes: `$?`, `exit N`, conventions (0 success, nonzero failure, 2 for usage errors).
- Conditions and tests: `if`, `[[ … ]]`, string and numeric comparisons, `-f`/`-d`/`-x` file tests, `case`.
- Loops: `for` over a range or a list, `while`, a counter loop for repetition.
- Pipes and redirection: `>`, `>>`, `2>`, `2>&1`, `/dev/null`, here-documents.
- Strict mode: `set -e`, `set -u`, `set -o pipefail`; the places where `set -e` does not trigger (inside `if` conditions, `||`, `&&` chains) and why explicit checks are still needed.
- `trap` on `EXIT` and `ERR` for cleanup and reporting.
- CMake from the command line: `cmake -S . -B <dir> -DCMAKE_BUILD_TYPE=…`, `cmake --build <dir>`, `ctest --test-dir <dir> --output-on-failure`.

### During Implementation
- Proving that a script fails: break a test or a source file on purpose, observe the nonzero exit, then revert.
- `shellcheck`, if it is installed, to find quoting mistakes.

## Practical Task
Add a `scripts/` directory with:
1. A build script that configures, builds and runs CTest for Debug and Release, each in its own build directory.
2. A clean-build option or script that deletes only the build directories it owns, then rebuilds.
3. A repeat script that runs a given command N times, stops at the first failure, and reports the failing
   iteration and its exit code.

The scripts must work on macOS and in the VM. The interface (names, options) is your decision.

## Scope Boundaries
- No compiler selection or warning flags (L13), no sanitizer configurations (L32), no CI (M26).
- No changes to source code or tests, apart from a temporary, reverted break used to prove failure detection.
- Don't wrap CMake in a large framework; keep each script short and readable.

## Acceptance Criteria
- [ ] The build script exits 0 when everything passes, and nonzero when configure, build or any test fails (each case shown by a temporary break, then reverted).
- [ ] Debug and Release use separate build directories, and both run CTest.
- [ ] The clean step can never delete anything outside the project's build directories (the paths are fixed or validated).
- [ ] The repeat script runs a command N times, reports the first failing iteration and its exit code, and exits nonzero on failure.
- [ ] Invalid arguments (missing N, non-numeric N) print a usage message to stderr and exit nonzero.
- [ ] All scripts use strict mode and quote their variables, and they work from a path containing a space.
- [ ] The scripts run on macOS and in the VM, and the README documents them.

## Validation
Run each script on both machines. For the failure cases, introduce one failing test and one compile error, run the
scripts, record the exit codes, and revert. Run the repeat script with `true`, with `false`, and with a command
that fails only on some runs.

## Engineering Decisions
- One script with options vs. several small scripts. Record the reason in the README; no ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation: 2–3 hours
- Testing and documentation: about 1 hour

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
