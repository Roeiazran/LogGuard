# M08 — Error handling and usable CLI

**Status:** Implementing
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M07.

### Before implementation
- Error-handling strategies: return values, `std::optional`, exceptions (`throw`, `try`/`catch`, the `std::exception` hierarchy, `what()`); when to choose each.
- Basic exception safety: what the basic and strong guarantees mean (introductory).
- Expected bad input vs. fatal failure; error messages on `std::cerr`; consistent nonzero exit codes.
- Numeric argument parsing with `std::from_chars`: the result's `ec` and `ptr`, detecting partial input, `std::errc::invalid_argument`, `std::errc::result_out_of_range`; comparison with `std::stoi` (which throws).

### During implementation
- Basic debugging workflow: reproduce the failure, inspect state (prints or a debugger: breakpoint, step, print a variable), identify the cause, verify the fix.

## Implementation task
Make the ERROR threshold configurable through an optional positive integer argument (default 2):
`logguard <file> [threshold]`. Reject invalid arguments and thresholds. Malformed records must stay recoverable,
and I/O failures must stay fatal. Add representative automated or command-line checks.

## Acceptance criteria
- [ ] `logguard sample.log` uses threshold 2; `logguard sample.log 3` uses 3; the alert line shows the threshold used.
- [ ] Each of these thresholds is rejected with a message on `stderr` and a nonzero exit code: `0`, `-1`, `abc`, `5x`, an empty string, and a value larger than the integer type can hold.
- [ ] Extra arguments are rejected with a usage message and a nonzero exit code.
- [ ] Malformed records are still counted with exit code 0; a missing file still gives a nonzero exit code.
- [ ] The threshold cases above are covered by automated tests or scripted command-line checks.
- [ ] All existing parser and analyzer tests pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** error-handling strategies and return values; `std::optional` and `std::nullopt`; exceptions
(`throw`, `try` and `catch`); the `std::exception` hierarchy and `what()`; exception propagation and stack
unwinding; basic and strong exception safety guarantees; recoverable vs. fatal errors; standard output, standard
error and exit codes; numeric parsing with `std::from_chars` and `std::stoi`; error codes, partial parsing and
integer overflow detection; debugging workflow and debugger operations; debug builds and regression testing.

**Learning assessment (ChatGPT):** Completed all six theoretical lessons and the lesson-level assessments. Showed
strong understanding of error-handling strategies, exceptions and RAII, and of the basic and strong exception safety
guarantees; good understanding of CLI error reporting, numeric parsing and debugging. Based on theoretical questions
and code-tracing exercises; practical mastery not yet verified.

**Area for practical reinforcement:** checking both `ec` and `ptr` when validating numeric input with
`std::from_chars`.
