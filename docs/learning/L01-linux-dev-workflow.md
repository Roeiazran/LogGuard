# L01 — Linux Development Workflow

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 2 — Linux Foundations

## Deliverable Type
Engineering Tooling (T)

## Prerequisites
M10

## Objective
Make the existing Ubuntu ARM64 VM a reliable second development environment for LogGuard. Every later Linux
milestone builds, tests and debugs inside it, so the workflow between macOS and the VM must be fast, reproducible
and documented. This milestone reuses the VM that already exists; it doesn't reinstall Ubuntu.

## Learning Topics

### Before Implementation
**Quick diagnostic (familiar material).** Answer these without notes. Study only what you can't answer.
- What is the difference between `/home/user/logs`, `logs` and `~/logs`, and how does `cd` resolve each one?
- What do `rwxr-x---` and `chmod 640` mean for the owner, the group and others? Why does `root` bypass read permission?
- What does `$?` hold after a pipeline, and what exit status means success?
- What is the difference between `apt update` and `apt upgrade`, and why do `apt install` steps need `sudo`?

**Topics.**
- The VM as a development host: UTM networking modes (shared network vs. bridged), the guest IP address, and why the VM's address can change.
- SSH: key pairs (`ssh-keygen`, Ed25519), installing a public key (`ssh-copy-id`, `~/.ssh/authorized_keys`), file permissions that SSH enforces on `~/.ssh`, host aliases in `~/.ssh/config`, `known_hosts` and the host-key warning.
- Remote development options: editing inside the VM through an editor's remote-SSH mode vs. editing on macOS and syncing (`rsync`, `scp`) vs. two Git clones. Their trade-offs: one source of truth, line endings, file timestamps and build directories.
- Filesystem navigation and inspection: `pwd`, `ls -la`, `find`, `du -sh`, `df -h`, `file`, `less`, `tail -f`.
- Users, groups and permissions: `id`, `chmod`, `chown`, the execute bit on scripts and directories.
- Environment variables: `env`, `export`, `PATH`, how a child process inherits the environment, and shell startup files (`~/.bashrc` vs. `~/.profile`).
- Package management: `apt search`, `apt show`, `apt install`, `dpkg -l`; installing only what a milestone needs (`build-essential`, `cmake`, `git`, `gdb`).
- Git between two machines: one remote, `git pull --rebase` vs. merge, never building in the shared source directory, ignoring build output.

### During Implementation
- Recording tool versions by command (`gcc --version`, `cmake --version`, `uname -m`, `lsb_release -a`) instead of assuming them.
- Fixing a failed SSH login with `ssh -v`.
- Comparing the macOS (AppleClang) and Linux (GCC) builds of the same commit.

## Practical Task
1. Configure key-based SSH from macOS to the VM with a host alias.
2. Choose and set up one way to move code between the machines, with a single source of truth.
3. Install only the missing build tools in the VM.
4. Configure, build and run the existing LogGuard in the VM from a clean build directory, and run all existing tests.
5. Document the environment (VM resources, Ubuntu version, architecture, tool versions) and the workflow in the README.

The application itself doesn't change.

## Scope Boundaries
- No changes to source code, tests or CMake files.
- No build scripts yet (L02), no compiler comparison (L03), no POSIX code (L05).
- No reinstallation of Ubuntu and no new VM.

## Acceptance Criteria
- [ ] `ssh <alias>` from macOS logs in to the VM with a key and without a password prompt.
- [ ] The README records the VM configuration, Ubuntu version, `uname -m` output, and the GCC and CMake versions, all taken from command output.
- [ ] The README describes how code moves between macOS and the VM, and which side is the source of truth.
- [ ] A clean configure, build and `ctest --output-on-failure` succeed in the VM, with every existing test passing.
- [ ] The CLI run on `sample.log` in the VM produces output identical to `tests/expected/sample.out` (checked with `diff`).
- [ ] The macOS build and tests still pass from the same commit.

## Validation
Run the documented commands from a new terminal on macOS: connect with the alias, update the code in the VM,
configure into a new build directory, build, run `ctest` and `diff` the sample output. Every command in the README
must have actually been executed.

## Engineering Decisions
- How code moves between machines (remote editing, sync or two clones). Record the choice and the reason in the
  README; no ADR is needed.

## Estimated Effort
- Learning: 1–2 hours
- Implementation: 1–2 hours
- Testing and documentation: about 1 hour

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
