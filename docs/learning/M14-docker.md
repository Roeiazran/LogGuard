# M14 — Docker

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M11.

### Before implementation
- Images vs. containers; what a container shares with the host.
- Dockerfile instructions: `FROM`, `RUN`, `COPY`, `WORKDIR`, `ENTRYPOINT`/`CMD`.
- The build context and `.dockerignore`; image layers and the build cache.
- Bind mounts, for giving a container access to host files.
- `docker build` and `docker run`; container exit codes.
- Reproducibility basics: pinning base-image versions; image CPU architecture (for example arm64 vs. amd64).

### During implementation
- Rebuilding without the cache (`--no-cache`) to check a clean build.

## Implementation task
Create a small Linux container that builds and runs the existing C++ CLI. Document how to analyze a sample file
mounted from the host. No orchestration and no production infrastructure.

## Acceptance criteria
- [ ] `docker build --no-cache` succeeds from a clean checkout.
- [ ] The tests run successfully inside the container (during the build or with a documented run command).
- [ ] Analyzing a bind-mounted sample in the container gives output identical to the local run (compared with `diff`).
- [ ] A missing input file gives a nonzero `docker run` exit code.
- [ ] Build output and other unneeded files are excluded through `.dockerignore`.
- [ ] The README documents the exact build and run commands.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
