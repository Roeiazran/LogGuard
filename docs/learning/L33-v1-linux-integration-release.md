# L33 — V1 Linux Integration and Release

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 4 — Linux Processes and Concurrency

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L30, L31, L32, M25, M24

## Objective
Prove that V1 works as a whole: both application variants, every input path, the optional integrations, and the
tooling. The result is a validated, documented V1 that is ready for a release, plus a reproducible demonstration.
No new features.

## Learning Topics

### Before Implementation
- Regression testing: which tests prove each capability, in which configurations, and what is still checked manually.
- Release readiness: a checklist, known issues, semantic versioning, release notes.
- Architecture review: comparing `docs/ARCHITECTURE.md` with the actual targets, dependencies and behavior.

### During Implementation
- Verifying documentation from a fresh clone.
- Writing a short, repeatable demonstration script.

## Practical Task
Validate and document V1:
- the portable build and tests on macOS and on Linux;
- the Linux-specific build and tests on Ubuntu;
- Debug and Release builds, and the sanitizer configurations;
- the stream reader vs. the POSIX reader, sequential vs. concurrent results, standard-input analysis and signal
  handling;
- the optional HTTP and SQLite integrations, with their options on and off;
- resource-leak checks (descriptors, memory);
- the Docker build and CI;
- a documentation and architecture review;
- a reproducible demonstration procedure.

Fix regressions with tests. Prepare release notes for a future V1 release.

## Scope Boundaries
- No new features and no V2 work.
- Don't publish a release, push tags or push commits; the developer does that after review.

## Acceptance Criteria
- [ ] The portable application builds and passes all tests on macOS and on Linux, in Debug and Release.
- [ ] The Linux application builds and passes all tests on Ubuntu, in Debug and Release.
- [ ] The ASan+UBSan and TSan configurations are clean (TSan in the VM or CI).
- [ ] The §1 contract is unchanged: the v0.1.0 end-to-end test passes unchanged.
- [ ] File-reader, sequential/concurrent, standard-input and signal-handling comparisons pass, and their results are recorded in a short validation report.
- [ ] The HTTP and SQLite integrations pass their tests with their options on, and the project builds without them with the options off.
- [ ] Descriptor and memory leak checks are clean for the Linux application (Valgrind or LSan, and `/proc/<pid>/fd`).
- [ ] The Docker image builds without cache and reproduces the native output; CI is green.
- [ ] `docs/ARCHITECTURE.md` and the README match the implementation, and every difference is resolved or documented.
- [ ] A demonstration procedure (commands and expected output) is written and rehearsed from a fresh clone.
- [ ] Release notes and a known-issues list are drafted; no release is published.

## Validation
Follow the README and the demonstration procedure from a fresh clone on macOS and in the VM. Run the L12 scripts
for every configuration, and check the latest CI run.

## Engineering Decisions
- Whether any ADR is superseded by what was learned during V1. Record superseding ADRs if so.

## Estimated Effort
- Learning: 1–2 hours
- Implementation (validation and fixes): 4–8 hours
- Testing and documentation: 3–5 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
