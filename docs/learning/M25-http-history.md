# M25 — Persistent HTTP analysis history

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M20, M24.

### Before implementation
- API contract design: resource representations, status codes, bounded result sets (limits).
- JSON serialization of stored summaries.
- Layering: HTTP handlers → analysis → persistence, with no SQL in handlers.
- Concurrency in the chosen HTTP library's request handling; SQLite threading modes; a simple safe strategy (for example, serialized database access).
- Transactions for consistent writes.

### During implementation
- Integration tests that restart the server between steps.

## Implementation task
Save completed analyses through the existing local HTTP API. Add a read-only endpoint that returns recent
summaries, with a capped limit. Use a simple, safe connection strategy or serialized database access. No user
accounts, ORM, arbitrary SQL or log-file uploads.

## Acceptance criteria
- [ ] A successful analysis request stores a summary.
- [ ] The history endpoint returns the most recent summaries, and a requested limit above the cap is handled as documented.
- [ ] Integration tests verify: creation, retrieval after a server restart, the result limit, and a database failure returning a JSON 5xx error.
- [ ] At least 20 concurrent analysis requests store exactly 20 summaries, without errors.
- [ ] The CLI and the analysis endpoint still work; raw logs are not stored.
- [ ] The API documentation is updated.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
