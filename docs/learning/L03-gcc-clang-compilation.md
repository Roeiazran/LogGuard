# L03 — GCC, Clang and Compilation

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L02

## Objective
Understand what the compiler driver does between `.cpp` and the executable, and make LogGuard build cleanly with
GCC and Clang and with useful warnings. Two compilers catch different mistakes, and later milestones (sanitizers,
CI) rely on a warning-clean build.

## Learning Topics

### Before Implementation
**Quick diagnostic (from M01 and M05).**
- Which errors come from the compiler, and which from the linker? Give one example of each.
- Why does a header need include guards, but a `.cpp` file doesn't?

**Topics.**
- The four stages and their outputs: preprocessing (`-E`, macros, `#include` expansion), compilation to assembly (`-S`), assembling to an object file (`-c`), linking. Inspecting each stage on one LogGuard source file.
- The compiler driver: `g++`/`clang++` call the preprocessor, compiler, assembler and linker; `-v` shows the real commands and the include search paths.
- GCC vs. Clang on Linux, and AppleClang on macOS: the same language standard, different diagnostics, different default standard libraries (`libstdc++` vs. `libc++` on macOS).
- Warnings: `-Wall`, `-Wextra`, `-Wpedantic`, `-Wshadow`, `-Wconversion` (and why it can be noisy), `-Werror` and why it should be opt-in.
- Applying flags per target in CMake (`target_compile_options`, generator expressions for compiler IDs) instead of global flags.
- Debug and Release: `CMAKE_BUILD_TYPE`, `-O0 -g` vs. `-O2`/`-O3`, `NDEBUG`, and what changes in the binary.
- Choosing the compiler: `CC`/`CXX` and `CMAKE_CXX_COMPILER`, and why CMake reads them only on the first configure of a build directory.

### During Implementation
- Reading the same error from both compilers and comparing the messages.
- Checking which flags a target actually received (`cmake --build <dir> -v`).

## Practical Task
1. Install Clang in the VM if it isn't present.
2. Build LogGuard with GCC and Clang in separate build directories, Debug and Release, and run all tests.
3. Enable a warning set on the project's own targets, and fix or justify every warning.
4. Add an opt-in option that turns warnings into errors.
5. Document the compiler differences you observed: warnings, error messages, build time or binary size.

## Scope Boundaries
- No static/shared library changes (L04), no sanitizers (L13).
- Warning fixes must not change behavior; the end-to-end test must pass unchanged.
- Don't add global flags that would also apply to external code introduced later.

## Acceptance Criteria
- [ ] LogGuard builds with GCC and Clang (in the VM) and AppleClang (on macOS), in Debug and Release, and all tests pass in every configuration.
- [ ] The project's targets build with the chosen warning set and zero warnings under each compiler, or each remaining warning is suppressed narrowly with a comment explaining why.
- [ ] A CMake option enables warnings-as-errors; it is off by default, and the L02 build script can enable it.
- [ ] The compiler is selected through `CC`/`CXX` (or the CMake variable) in a new build directory, and the README records how.
- [ ] The README records the compiler versions (from command output) and at least three observed differences between the compilers.
- [ ] The outputs of `-E`, `-S` and `-c` for one source file were inspected, and short notes say what each contains.

## Validation
Run the L02 script once per compiler with warnings-as-errors enabled. Re-run the end-to-end test. Show that a
stale build directory keeps its old compiler, and that a new directory picks up the new one.

## Engineering Decisions
- Which warnings to enable, and how to handle warnings that only one compiler reports. Document the choice in the
  README or `CMakeLists.txt` comments; no ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation: 2–3 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
