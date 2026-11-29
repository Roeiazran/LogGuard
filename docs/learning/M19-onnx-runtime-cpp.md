# M19 — ONNX Runtime in C++

**Status:** Not started
**Estimated duration:** 1–2 days (split into "dependency setup" and "integration" if needed)

## Learning topics
Prerequisites: M10, M18.

### Before implementation
- Using an external prebuilt C++ library with CMake: `find_package` and imported targets, or explicit include and link paths; matching the library to your CPU architecture and compiler.
- The ONNX Runtime C++ API: environment, session options, session, creating input tensors, `Run`, reading output tensors, input/output names, error handling with exceptions.
- RAII in a third-party C++ API.
- Training/inference feature parity: why the C++ features must exactly match the Python features; contract tests with shared fixtures.

### During implementation
- Runtime shared-library loading problems (library search paths) and how to diagnose them.

## Implementation task
Add an optional native C++ inference mode that uses the existing feature contract, and keep the rule detector
available. Using shared fixtures, make sure C++ feature extraction agrees with the Python training path. No Python
process may be needed during native inference.

## Acceptance criteria
- [ ] On the shared fixtures, C++ feature vectors equal the Python feature vectors (exactly or within a recorded tolerance).
- [ ] On the fixtures, C++ model scores match the verified Python ONNX reference within the recorded tolerance.
- [ ] A missing model file or an incompatible model gives an understandable error and a nonzero exit code, without crashing.
- [ ] The rule-only CLI remains usable, and its tests pass.
- [ ] No Python process is started during native inference.
- [ ] Build and run instructions for the inference mode are documented.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
