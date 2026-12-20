# M10 — Testing, documentation and first release

**Status:** Implementing
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M04–M09.

### Before implementation
- Unit vs. integration vs. end-to-end tests; boundary cases; regression tests; readable test names.
- CMake build types (`Debug`, `Release`, `CMAKE_BUILD_TYPE`); why `assert` checks disappear when `NDEBUG` is defined, and how to write test checks that work in every configuration.
- The CTest workflow from a clean build directory; `ctest --output-on-failure`.

### During implementation
- End-to-end testing by comparing actual program output with an expected output file.
- Release documentation: README sections (description, features, build, test, usage, limitations, roadmap); semantic versioning; Git tags.

## Implementation task
Consolidate the parser, analyzer and CLI checks, and verify the final behavior against the contract in
`docs/ARCHITECTURE.md` §1. Add sample data and its expected output. Update the README with the actual build, test
and run commands, the features, the limitations and the future roadmap. Add no new infrastructure.

## Acceptance criteria
- [ ] Every rule of the §1 contract is covered by at least one automated test: record format, malformed cases, fatal I/O errors, exit codes, threshold default and validation, alert rule.
- [ ] An end-to-end test runs the executable on the committed sample and compares its output with the committed expected output.
- [ ] All tests pass in both Debug and Release builds. A deliberately broken check fails in Release as well (the change is then reverted).
- [ ] Following only the README, a fresh clone in a new directory configures, builds, tests and runs successfully.
- [ ] The README lists features, limitations and the roadmap; every command in it was actually executed.
- [ ] Optional: tag `v0.1.0`.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** unit, integration and end-to-end testing; boundary value analysis and regression testing;
readable test names and the AAA (Arrange, Act, Assert) pattern; Debug and Release build configurations; assertions
and `NDEBUG`; the CTest workflow and clean builds.

**Learning assessment (ChatGPT):** Pre-implementation theoretical learning completed; ready for implementation.

**Area for practical reinforcement:** verifying that failing tests are detected in Release.
