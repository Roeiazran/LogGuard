# M24 — SQL and SQLite persistence

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M10, M19 (external library linking).

### Before implementation
- Relational tables, column types, primary keys.
- SQL: `CREATE TABLE` (`IF NOT EXISTS`), `INSERT`, `SELECT`, `ORDER BY`, `LIMIT`; transactions (`BEGIN`, `COMMIT`, `ROLLBACK`).
- The SQLite C API: opening and closing a connection, preparing statements, binding parameters, stepping through results, finalizing statements, error codes and messages.
- SQL injection, and why bound parameters prevent it.
- RAII wrappers for database handles and statements.

### During implementation
- Using a temporary database file in tests.

## Implementation task
Add a small SQLite-backed repository for analysis summaries: timestamp, counts, detector mode and alert result.
Keep the local database file outside Git, and provide a reproducible schema-initialization step. Store summaries
only, never raw log messages or uploaded files. Persistence stays optional for the standalone CLI.

## Acceptance criteria
- [ ] Schema initialization is reproducible and can be run more than once safely.
- [ ] A saved summary can be read back after the process restarts.
- [ ] Multiple summaries are retrieved in a deterministic, documented order.
- [ ] Every statement that uses external values uses bound parameters.
- [ ] Database errors (for example an unwritable path) produce a clear error, not a crash.
- [ ] Tests use a temporary database and pass under `ctest`.
- [ ] No raw log text is stored; the database file is ignored by Git; the CLI works without persistence.
- [ ] In review, the developer explains why bound parameters matter.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
