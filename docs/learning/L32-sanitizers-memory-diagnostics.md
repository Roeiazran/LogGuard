# L32 — Sanitizers and Memory Diagnostics

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L17, M19, M20, M21, M26

## Objective
Make undefined behavior, memory errors and data races visible automatically. Separate sanitizer builds run the
whole test suite, including the concurrency code from M19, M20 and M21, locally and in CI. By the end of V1, "the
tests pass" also means "the sanitizers are clean".

## Learning Topics

### Before Implementation
- Undefined behavior: out-of-bounds access, use-after-free, double free, uninitialized reads, signed overflow, invalid shifts, null dereference, data races; why UB can appear only in Release builds.
- AddressSanitizer: shadow memory, redzones, what it detects (heap/stack/global overflows, use-after-free, use-after-return); `-fsanitize=address -fno-omit-frame-pointer -g`.
- LeakSanitizer: leak reports at exit, and how it is enabled with ASan on Linux.
- UndefinedBehaviorSanitizer: the checks it adds; `-fsanitize=undefined`; making it fail the run (`-fno-sanitize-recover`, `UBSAN_OPTIONS=halt_on_error=1`).
- ThreadSanitizer: happens-before tracking, data-race reports with two stacks, `-fsanitize=thread`; why it can't be combined with ASan; its overhead.
- ARM64 VM restrictions: TSan can fail with "unexpected memory mapping" under high ASLR entropy; lowering `vm.mmap_rnd_bits` needs `sudo`; the alternative is the Linux CI runner.
- Valgrind Memcheck vs. ASan: speed, coverage, when to use each; Valgrind's Helgrind/DRD at a conceptual level.
- Reading reports: the first frame in your code, the allocation and free stacks, and suppressions (only with justification).
- Separate build directories per sanitizer configuration, and adding them to the L12 scripts and the M26 CI.

### During Implementation
- Confirming each tool on a known bug before trusting a clean result.
- "No report" means no bug on the tested paths, not no bug.

## Practical Task
1. In `exercises/`, write short isolated programs, each with one bug that a specific tool should catch: a heap
   overflow, a use-after-free, a leak, a signed overflow and a data race. Keep them out of the test suite.
2. Add CMake configurations for ASan with UBSan (and LSan), and for TSan, each in a separate build directory.
3. Run the full test suite, including the concurrency tests, under each configuration.
4. Add a sanitizer job to the M26 CI workflow; run TSan there if it can't run in the VM.
5. Fix every real finding with a regression test.

## Scope Boundaries
- No fuzzing, static analysis frameworks or MemorySanitizer.
- Don't combine incompatible sanitizers in one build.
- Deliberate bugs stay in isolated exercises only.

## Acceptance Criteria
- [ ] Each isolated bug is detected by its intended tool, and the key report line is recorded in a comment.
- [ ] All tests pass under ASan with UBSan and LSan, with no reports.
- [ ] All tests, including M19, M20 and M21 concurrency code, pass under TSan with no reports, in the VM or in CI (the VM limitation and the attempted workaround are recorded if needed).
- [ ] UBSan is configured to fail the run on the first error.
- [ ] The L12 scripts can build and test each sanitizer configuration, and the CI workflow runs at least the ASan+UBSan job on every push.
- [ ] Each real product bug found is fixed with a regression test, or "none found" is recorded.

## Validation
Run each sanitizer configuration with the L12 script in the VM, and check the CI run. Temporarily introduce one
bug in a test to confirm that the CI sanitizer job fails, then revert.

## Engineering Decisions
- Which sanitizer jobs run on every push and which run on demand, given their cost. Record it in the README; no
  ADR.

## Estimated Effort
- Learning: 3–4 hours
- Implementation: 3–5 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
