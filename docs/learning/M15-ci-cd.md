# M15 — CI/CD

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L02, L03, L06

## Objective
Build and test LogGuard automatically on every change, for both the portable application and the Linux-specific
build, and produce downloadable artifacts. CI also becomes the fallback environment for sanitizers that don't
run well in the ARM64 VM (L13).

## Learning Topics

### Before Implementation
- Continuous integration; continuous delivery vs. continuous deployment.
- GitHub Actions: workflow YAML files, triggers (`push`, `pull_request`, `workflow_dispatch`, tag pushes), jobs, runners (`ubuntu-latest`, `macos-latest`), steps (`uses` vs. `run`), and job dependencies.
- Build matrices: compiler, build type and operating system, and keeping the matrix small.
- Reusing the L02 scripts in CI instead of duplicating commands.
- Separating jobs: the portable build on Linux and macOS, and the Linux-specific build on Linux only; optional integrations built with their options on in a separate job.
- Artifacts: `actions/upload-artifact`, naming, retention.
- Runner architecture (usually x86-64) vs. the VM (ARM64), and what that means for test results.
- Secrets and permissions: why this project needs none, and the least-privilege `permissions:` setting.

### During Implementation
- Reading workflow logs to diagnose a failure.
- A flaky concurrency test: fix it, don't retry it.

## Practical Task
Create GitHub Actions workflows that:
1. configure, build and run CTest for the portable application on Linux and macOS;
2. build and test the Linux-specific application on Linux;
3. produce downloadable build artifacts from a manual or tag-triggered workflow.

Structure the workflow so that a sanitizer job can be added in L13.

## Scope Boundaries
- No automatic deployment and no release publishing.
- No sanitizer job yet (L13 adds it).
- Keep the matrix small; correctness first.

## Acceptance Criteria
- [ ] CI configures, builds and runs `ctest` for every push and pull request, for the portable build on Linux and macOS and the Linux-specific build on Linux.
- [ ] A deliberately failing test makes the workflow fail, and it passes again after the revert; both runs are linked in the notes.
- [ ] A manual or tag-triggered workflow uploads the built executables as artifacts.
- [ ] The workflow reuses the L02 scripts (or documents why a step differs).
- [ ] The workflow has least-privilege permissions and no deployment step.
- [ ] The README documents each workflow.

## Validation
Push a branch with a failing test, check that CI fails, revert, and check that it passes. Download an artifact and
run it on a matching system.

## Engineering Decisions
- Which configurations the matrix covers, and why. Record it in the README; no ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation: 3–5 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
