# M25 — HTTP Analysis History

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
M12, M20, M24

## Objective
Connect the two optional integrations: every completed analysis through the HTTP API is stored in SQLite, and a
read-only endpoint returns recent results. This is LogGuard's first layered application (transport → analysis →
persistence) with concurrent requests touching shared state.

## Learning Topics

### Before Implementation
- API contract design: resource representations, a bounded result set (`limit` with a maximum), status codes for errors, documenting the contract.
- JSON serialization of stored summaries, including timestamps.
- Layering: HTTP handlers → analysis → repository; no SQL in handlers and no HTTP types in the repository.
- Concurrency: the HTTP library's request threading, SQLite threading modes (`SQLITE_OPEN_FULLMUTEX`, serialized vs. multi-thread), one connection per request vs. a shared connection protected by a mutex, and `SQLITE_BUSY`.
- Transactions for consistent writes.
- Configuration: where the database path comes from, and defaults.

### During Implementation
- Integration tests that restart the server between steps.
- Sending concurrent requests from a test or a small script.

## Practical Task
- Save a summary for each successful analysis request.
- Add a read-only endpoint that returns the most recent summaries with a capped limit.
- Choose a simple, safe database-access strategy for concurrent requests and document it.
- Keep both integrations optional and isolated from the core.

## Scope Boundaries
- No user accounts, authentication, ORM, arbitrary SQL, deletion endpoints or log-file uploads.
- No frontend (V6) and no deployment.
- No raw log storage.

## Acceptance Criteria
- [ ] A successful analysis request stores exactly one summary; a failed request stores none.
- [ ] The history endpoint returns the most recent summaries in a documented order; a requested limit above the cap is handled as documented, and an invalid limit returns 400.
- [ ] Summaries survive a server restart (integration test).
- [ ] A database failure (for example an unwritable path) returns a JSON 5xx error, and the server keeps running.
- [ ] At least 20 concurrent analysis requests store exactly 20 summaries, without errors, across repeated runs.
- [ ] The CLI and the analysis endpoint still work with persistence disabled; no raw log text is stored.
- [ ] The API documentation is updated.

## Validation
Run the integration tests through the repeat script in the VM. Inspect the database with the `sqlite3` tool after
the concurrent test, and count the rows.

## Engineering Decisions
- The database-access strategy under concurrent requests. Record it in the documentation; write an ADR only if it
  changes the ADR 0006 approach to optional integrations.

## Estimated Effort
- Learning: 2–4 hours
- Implementation: 4–6 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
