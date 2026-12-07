# M04 — Parse structured records

**Status:** Implementing
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M02, M03.

### Before implementation
- `struct`; `enum class` vs. plain `enum`; initialization (aggregate initialization, default member initializers); basic value semantics (a copy owns its own data).
- `std::string` operations: `empty`, `find`, `substr`, comparison; `std::istringstream` with `>>` to extract tokens, then `std::getline` to read the remainder of a line; how whitespace is handled.
- Returning results from functions; `const` correctness; `std::optional` (`has_value`, `value`, `std::nullopt`) to represent "valid result or parse failure".
- Input validation; recoverable errors (skip a bad line) vs. fatal errors (cannot read the file).
- Minimal header/source split (pulled forward from M05, because the parser must be shared by the application and a test): declaring a function in a header, defining it in a `.cpp` file, include guards.
- Introductory unit testing without a framework: a test executable that checks inputs against expected outputs and returns nonzero on failure; CMake `enable_testing()` and `add_test()`; running `ctest`.

### During implementation
- Converting severity text to an `enum class` value.
- Edge cases: leading/trailing whitespace, tabs, a message containing several spaces.
- `assert` and why defining `NDEBUG` (typical in Release builds) disables it. M10 revisits this.

## Implementation task
Parse each line into a timestamp, severity and message. Print valid records; count and skip malformed lines, and
continue processing. Isolate the parser so it can be tested. Add a `tests/` directory with a minimal parser test
executable registered with CTest. Do not add an external test framework.

## Acceptance criteria
- [ ] Each valid line yields a record with a timestamp, an `enum class` severity, and a message.
- [ ] A multi-word message is preserved.
- [ ] Blank lines, unknown severities, and lines with missing fields are counted as malformed and skipped. Processing continues, and the exit code is 0.
- [ ] `ctest` runs the parser tests and they pass. The tests cover: a valid record, a multi-word message, an unknown severity, a blank line, a missing severity, and a missing message.
- [ ] Temporarily breaking one expected value makes `ctest` fail (the change is then reverted).
- [ ] A test shows that a parsed record stays valid after the source line string is changed or destroyed.
- [ ] M02 behavior for missing and empty files is unchanged.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** structs and aggregate initialization; default member initializers; structs vs. classes;
unscoped and scoped enumerations, enum type safety and explicit conversions; value semantics and memberwise copying;
reference semantics and pointer aliasing; returning objects by value; string operations (`empty()`, `find()`,
`substr()`, `npos`, comparison); parsing with `std::istringstream`, token extraction, whitespace handling, `std::ws`
and `std::getline`; const correctness; `std::optional` (`std::nullopt`, `has_value()`, `value()`), optional
ownership and object lifetime; input validation and malformed records; recoverable vs. fatal errors; separation of
concerns; function declarations and definitions; header/source separation and include guards; unit testing without
external frameworks; assertions, `NDEBUG` and assertion side effects; CMake test registration and CTest; test failure
detection through exit codes.

**Learning assessment (ChatGPT):** Completed all nine theoretical lessons, all lesson-level assessments and the final
combined assessment. Showed strong understanding of structs, enums, optional results, modularity, error
classification and unit testing, and sufficient understanding of string parsing and value semantics to proceed. Based
on theoretical questions and code-tracing exercises; practical mastery not yet verified.

**Areas for practical reinforcement:**
- Separating parsing responsibility from application-level error accounting.
- Distinguishing assertion failure and abnormal termination from an explicit nonzero exit code.
