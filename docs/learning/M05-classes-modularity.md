# M05 — Classes, modularity and separate compilation

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M03, M04.

### Before implementation
- Classes and objects; `public`/`private` members; encapsulation and class invariants.
- Constructors, member initializer lists, destructors, `const` member functions.
- `struct` vs. `class` (language difference and common convention); composition; separating responsibilities.
- Header/source separation in practice: include guards or `#pragma once`, declarations vs. definitions, the one-definition rule at a basic level, separate compilation and linking.
- CMake: adding several source files to a target; a basic static library with `add_library`; `target_link_libraries`; `target_include_directories`.

### During implementation
- Diagnosing common linker errors: an undefined symbol, a duplicate symbol.
- Organizing `src/` and `include/` only where it makes the code clearer.

## Implementation task
Introduce a small analyzer class that maintains the valid and malformed counts. Separate the parser, analyzer and
CLI into appropriate files. Keep the build and the parser tests working, and add a basic analyzer test.

## Acceptance criteria
- [ ] The analyzer class keeps its counts private and exposes them through `const` member functions. Outside code cannot put the counts into an inconsistent state.
- [ ] For a sample file with hand-calculated counts, the program reports the correct valid and malformed counts.
- [ ] Parser, analyzer and CLI are in separate header/source files; every header has an include guard (or `#pragma once`).
- [ ] The application and the tests share the same parser and analyzer code; the code is not duplicated.
- [ ] From an empty build directory, the build and `ctest` (parser and analyzer tests) succeed.
- [ ] In review, the developer explains the role of a header, a source file and a CMake target.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
