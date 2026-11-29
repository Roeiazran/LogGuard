# M15 — CI/CD basics

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M10 (M14 is helpful but not required).

### Before implementation
- Continuous integration; continuous delivery vs. continuous deployment.
- GitHub Actions: workflow YAML files, triggers (`push`, `pull_request`, `workflow_dispatch`, tag pushes), jobs, runners, steps (`uses` vs. `run`).
- Build artifacts: uploading a built executable from a workflow.

### During implementation
- Reading workflow logs to diagnose failures.

## Implementation task
Run the existing configure, build and CTest steps automatically on Linux for pushes and pull requests. Add a
simple manually triggered or tag-triggered workflow that produces a build artifact. No automatic deployment.

## Acceptance criteria
- [ ] The CI workflow configures, builds and runs `ctest` on a Linux runner for every push and pull request.
- [ ] A deliberately failing test makes the workflow fail, and the workflow is green again after the revert (both runs linked in the notes).
- [ ] A manual or tag-triggered workflow uploads the built executable as a downloadable artifact.
- [ ] No deployment step exists.
- [ ] The README documents what each workflow does.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
