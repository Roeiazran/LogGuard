# M25 — Docker

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
L11, L12

## Objective
Provide a reproducible Linux build of LogGuard in a container, so anyone with Docker gets the same toolchain and
the same results. It also prepares the ground for CI (M26), which runs on Linux.

## Learning Topics

### Before Implementation
- Images vs. containers; what a container shares with the host (the kernel) and what it isolates (filesystem, processes, network).
- Dockerfile instructions: `FROM`, `RUN`, `COPY`, `WORKDIR`, `ENTRYPOINT` vs. `CMD`, `USER`.
- The build context and `.dockerignore`; image layers and the build cache; ordering instructions so that dependency installation is cached.
- Multi-stage builds: a build stage with the compiler, and a smaller runtime stage with only the executable (optional, if it stays simple).
- Bind mounts (`-v`/`--mount`) for giving a container access to a host log file; file permissions and the container user.
- `docker build` and `docker run`; container exit codes and how they reach the host shell.
- Reproducibility: pinning the base-image version; image architecture (`linux/arm64` in the VM vs. `linux/amd64`).
- Installing Docker in the VM (needs `sudo`), and the `docker` group.

### During Implementation
- `docker build --no-cache` to check a clean build.
- `docker image ls` and `docker history` to inspect layers and size.

## Practical Task
Create a Dockerfile and `.dockerignore` that build LogGuard, run its tests, and run the CLI on a log file mounted
from the host. Document the build and run commands, and compare the container's output with the native output.

## Scope Boundaries
- No orchestration (Compose, Kubernetes), no registry publishing, no production infrastructure.
- Optional integrations (HTTP, SQLite) stay off in the default image unless you decide otherwise and document it.

## Acceptance Criteria
- [ ] `docker build --no-cache` succeeds from a clean checkout.
- [ ] The tests run successfully inside the container (during the build or through a documented command).
- [ ] Analyzing a bind-mounted `sample.log` in the container gives output identical to the native run (`diff`).
- [ ] A missing input file gives a nonzero `docker run` exit code.
- [ ] `.dockerignore` excludes build directories and other unneeded files.
- [ ] The base image is pinned, and the README documents the exact commands.

## Validation
Run the documented commands in the VM from a fresh clone. Compare outputs with `diff`, and check the exit codes
for the success and missing-file cases.

## Engineering Decisions
- Single-stage vs. multi-stage image. Record the reason in the README; no ADR.

## Estimated Effort
- Learning: 2–3 hours
- Implementation: 2–4 hours
- Testing and documentation: 1–2 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
