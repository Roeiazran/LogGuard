# 0002 — Framework-free tests with explicit checks, run by CTest

**Status:** Accepted
**Date:** 2026-12-07
**Milestone:** M04

## Context
M04 adds the first automated tests (parser behavior). The architecture rules out an external test framework at
this stage. CTest decides whether a test passes only from the test executable's exit code: 0 passes, nonzero fails.

## Decision
Each test executable is a plain C++ program registered with `add_test`. Checks go through a small helper,
`check(condition, description, failures)`, which prints `FAIL: <description>` to `stderr` and increments a failure
counter without stopping. Each case is its own function. `main` runs every case and returns `EXIT_FAILURE` if any
check failed, and `EXIT_SUCCESS` otherwise. Checks on an `std::optional` result first check `has_value()`, then read
its fields only inside a guard.

## Alternatives considered
- **`assert`.** On failure it aborts the process instead of returning an exit code, and it stops at the first
  failure. With `NDEBUG` defined (typical in Release builds), every check disappears and the tests pass while
  verifying nothing.
- **An external framework (GoogleTest, Catch2).** It brings richer output and fixtures, but adds a dependency and
  build configuration that the current scope doesn't need.

## Consequences
- Tests check behavior in every build configuration and report every failing check in one run;
  `ctest --output-on-failure` shows the `FAIL:` lines.
- Each check needs a unique, descriptive label so a failure points to its case.
- A test is trusted only after it has been seen to fail, by temporarily breaking an expected value.
- Later tests (M05 analyzer, M07, M08) follow the same pattern. Adopting a framework (for example in M10) would
  supersede this ADR.
