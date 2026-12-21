# L14 — ELF and Linking

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Practical Exercise (E)

## Prerequisites
L13

## Objective
See what a build actually produces. LogGuard already links its own static libraries (`parser`, `analyzer`, `cli`).
This milestone inspects them as ELF files, builds a shared variant, and diagnoses the linking failures that appear
once external libraries arrive (SQLite in M22, an HTTP library in M23).

## Learning Topics

### Before Implementation
**Quick diagnostic (computer architecture).**
- What is the difference between a symbol's declaration, definition and reference?
- What does an object file contain that the final executable has resolved?

**Topics.**
- ELF structure: the ELF header, sections (`.text`, `.data`, `.bss`, `.rodata`, `.symtab`, `.dynamic`) and segments; `file` and `readelf -h/-S/-s/-d`.
- Symbols: global vs. local, defined vs. undefined (`U` in `nm`), weak symbols at a basic level, the One Definition Rule.
- Name mangling: why C++ mangles names (overloading, namespaces), `nm` vs. `nm -C`, `c++filt`, `extern "C"`.
- Static libraries (`.a`): archives of object files, the order of libraries on the link line, why unused objects are not linked.
- Shared libraries (`.so`): position-independent code (`-fPIC`), `SONAME`, the dynamic loader (`ld-linux-aarch64.so.1`), the library search order (`RUNPATH`/`RPATH`, `LD_LIBRARY_PATH`, the system cache from `ldconfig`), `ldd`.
- CMake: `add_library(... STATIC|SHARED)`, `BUILD_SHARED_LIBS`, and where CMake sets `RUNPATH` in the build tree.
- ABI fundamentals: calling conventions, why a C++ ABI depends on the compiler and standard library, and why changing a class layout breaks binary compatibility.
- Architecture compatibility: AArch64 vs. x86-64 instruction sets; why an x86-64 binary doesn't run on the ARM64 VM.
- ELF (Linux) vs. Mach-O (macOS): `otool -L` vs. `ldd`, `.dylib` vs. `.so`.

### During Implementation
- `objdump -d` on a small function to connect source code with instructions.
- Reading linker errors: undefined reference, multiple definition, and a missing library at run time.

## Practical Task
1. Inspect the current LogGuard executable and its static libraries with `file`, `nm -C`, `readelf` and `objdump`.
2. Build a shared-library variant of an appropriate LogGuard library (or of a focused exercise library), run the
   tests with it, and compare it with the static build using `ldd` and `readelf -d`.
3. In `exercises/`, write a small example with overloaded functions in a namespace, and inspect its mangled and
   demangled symbols.
4. Reproduce and diagnose two failures: an undefined-reference link error, and a missing shared library at run time.
5. Compare one inspection on macOS (`otool -L`, `nm`) with Linux.

## Scope Boundaries
- Don't change the production build layout permanently unless you decide it's justified; a shared build can stay an
  option or a separate build directory.
- No symbol visibility tuning, linker scripts or versioned symbols.
- No external libraries yet (M23, M22).

## Acceptance Criteria
- [ ] The shared-library build passes all tests, and `ldd` shows the project library resolved from the build tree.
- [ ] Notes record, from real output, the ELF type of the executable and of each library, and the `NEEDED` entries and `RUNPATH` of the shared build.
- [ ] The mangled and demangled names of at least two overloads are recorded, with an explanation of what the mangled name encodes.
- [ ] The undefined-reference error is reproduced, its cause identified from the error message and `nm`, and fixed.
- [ ] The missing-shared-library error is reproduced at run time and diagnosed with `ldd`, and two fixes are explained (`RUNPATH` and `LD_LIBRARY_PATH`).
- [ ] One ELF vs. Mach-O comparison is recorded.
- [ ] The default build and all tests are unchanged on macOS and Linux.

## Validation
Rebuild from clean directories (static and shared) with the L12 script, then run the recorded inspection commands
again and compare the output with the notes.

## Engineering Decisions
- Whether LogGuard's libraries should stay static. For a single executable, static is usually simpler; record the
  reasoning in the notes. No ADR unless you change the default.

## Estimated Effort
- Learning: 3–4 hours
- Implementation: 2–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
