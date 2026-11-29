# M04 — Parse structured records

**Status:** Not started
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
- [ ] In review, the developer explains why a parse failure is not a fatal file error.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
