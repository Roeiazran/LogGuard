# M23 — HTTP API

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
M10, L14

## Objective
Expose the existing V1 analysis engine through an optional local HTTP API, so other programs can submit log text
and receive structured results. The transport is a thin layer over the unchanged parser and analyzer. It uses
only the V1 detection rule (the ERROR threshold), not the V2 rules.

## Learning Topics

### Before Implementation
- HTTP fundamentals: the request line, methods (`GET`, `POST`), headers (`Content-Type`, `Content-Length`), bodies, and status codes (200, 400, 404, 405, 413, 500).
- JSON: syntax, types, escaping strings, and choosing a C++ JSON library (check the license, maintenance and compatibility when the milestone starts).
- Choosing a small C++ HTTP server library (header-only vs. compiled, threading model, license); integrating it with CMake as an optional dependency (`FetchContent` or a system package).
- Separating transport from business logic: handlers translate HTTP to calls into the analyzer and back; no parsing or counting in handlers.
- Untrusted input: request body size limits, validating JSON fields, rejecting server file paths, binding to `127.0.0.1` by default.
- The server's threading model: whether handlers run concurrently, and what that means for shared state (connects to M18 and M19).
- Integration testing: starting the server on a free port, sending requests from a test, and shutting the server down cleanly.

### During Implementation
- Testing endpoints with `curl -v`.
- Checking the listening socket with `ss -tlnp` in the VM.

## Practical Task
Create an optional local HTTP server, built only when its option is enabled, with:
- a health endpoint that returns JSON;
- an analysis endpoint that accepts bounded log text (never a server file path), reuses the existing parser and
  analyzer, and returns the counts and the alert result as JSON;
- input validation, request size limits and JSON error responses;
- integration tests.

## Scope Boundaries
- No persistence (M24), no authentication, no frontend, no public deployment.
- No V2 detection rules; reuse the V1 analyzer as it is.
- The portable core must not depend on the HTTP or JSON libraries.

## Acceptance Criteria
- [ ] With the HTTP option off, the project builds and passes all tests without the HTTP and JSON libraries.
- [ ] By default the server listens only on `127.0.0.1` (shown with `ss -tln` or `lsof`).
- [ ] The health endpoint returns 200 with a JSON body.
- [ ] For the same input, the analysis endpoint returns the same counts and alert result as the CLI (integration test using the sample).
- [ ] An oversized body is rejected with 413 before analysis; malformed JSON or missing fields return 400 with a JSON error; unknown paths return 404.
- [ ] No endpoint reads files from client-supplied paths.
- [ ] Integration tests start and stop the server automatically and pass under `ctest`.
- [ ] The API is documented with example requests and responses.
- [ ] ADR 0006 records the HTTP and JSON library choices and how optional integrations are isolated from the core.

## Validation
Build with the option on and off. Run the integration tests in the VM and on macOS. Exercise each endpoint with
`curl`, including an oversized body and invalid JSON, and compare the analysis result with the CLI output.

## Engineering Decisions
- HTTP and JSON library selection (license, size, threading model).
- Where the optional integration code lives and how CMake enables it.
- **ADR required:** 0006 — HTTP/JSON libraries and isolation of optional integrations.

## Estimated Effort
- Learning: 3–5 hours
- Implementation: 5–8 hours
- Testing and documentation (including the ADR): 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
