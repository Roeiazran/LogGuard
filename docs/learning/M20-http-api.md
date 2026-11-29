# M20 — HTTP API

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M10.

### Before implementation
- HTTP basics: methods (`GET`, `POST`), status codes (200, 400, 404, 413, 500), headers (`Content-Type`), request and response bodies.
- JSON syntax, and options for producing and parsing JSON in C++. Choose a library when the milestone starts, after checking compatibility.
- Integrating a small C++ HTTP server library. Choose it when the milestone starts, after checking compatibility and license.
- Separating transport (HTTP handlers) from business logic (the existing parser and analyzer).
- Untrusted input: request size limits, validation, binding a server to localhost only.

### During implementation
- Testing endpoints with `curl`; automated integration tests against a running local server.

## Implementation task
Create a small local HTTP server with a health endpoint and an analysis endpoint. The analysis endpoint accepts
bounded log text, never server file paths, reuses the existing analyzer and returns structured JSON. Bind to
localhost by default. No authentication, database or public deployment.

## Acceptance criteria
- [ ] By default the server listens only on localhost.
- [ ] The health endpoint returns 200 with a JSON body.
- [ ] For the same input, the analysis endpoint returns the same counts and alert result as the CLI.
- [ ] Oversized request bodies are rejected without being analyzed, and malformed requests receive a 4xx response with a JSON error.
- [ ] No endpoint reads files from server paths supplied by the client.
- [ ] The CLI and all existing tests still pass, and integration tests for the API pass.
- [ ] The API is documented with example requests and responses.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
