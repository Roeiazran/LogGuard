# M24 — SQLite Persistence

## Status
Not started

## Version
V1 — Foundations & Linux Integration

## Learning Cycle
Cycle 3 — C++ Concurrency and Application Foundations

## Deliverable Type
Project Feature (P)

## Prerequisites
M10, L04

## Objective
Add an optional repository that stores analysis summaries in SQLite, as LogGuard's first external library. It
must stay optional: the portable core and the default CLI build and run without SQLite. M25 connects it to the
HTTP API.

## Learning Topics

### Before Implementation
- Relational basics: tables, column types (SQLite's type affinity), primary keys, `NOT NULL`, timestamps stored as text or integers.
- SQL: `CREATE TABLE IF NOT EXISTS`, `INSERT`, `SELECT`, `WHERE`, `ORDER BY`, `LIMIT`; transactions (`BEGIN`, `COMMIT`, `ROLLBACK`).
- The SQLite C API: `sqlite3_open_v2`, `sqlite3_close`, `sqlite3_prepare_v2`, `sqlite3_bind_*`, `sqlite3_step` and its return codes (`SQLITE_ROW`, `SQLITE_DONE`), `sqlite3_column_*`, `sqlite3_finalize`, `sqlite3_errmsg`.
- SQL injection, and why bound parameters prevent it.
- RAII for C resources: owners for the connection and for statements, using `std::unique_ptr` with a custom deleter or a small class (connects to M06 and L06).
- Linking an external library with CMake: `find_package(SQLite3)` or `pkg-config`, the system package (`libsqlite3-dev`), and making the dependency optional (`option()`, conditional targets).
- Keeping persistence outside the core: the analyzer produces a summary value; a separate component stores it.

### During Implementation
- Using a temporary database file in tests, and cleaning it up.
- Inspecting the database with the `sqlite3` command-line tool.

## Practical Task
Add an optional SQLite-backed repository for analysis summaries (for example a timestamp, the counts, the
detection settings and the alert result).
- Schema initialization is reproducible and safe to run repeatedly.
- The database file lives outside Git.
- Only summaries are stored, never raw log lines.
- The feature is enabled by a build option and, at run time, by a CLI choice of your design. With the option off,
  LogGuard builds without SQLite.

## Scope Boundaries
- No HTTP (M20, M25), no ORM, no migrations framework, no other database engines.
- No raw log storage.
- The portable core (parser, analyzer) must not include SQLite headers or link SQLite.

## Acceptance Criteria
- [ ] With the SQLite option off, the project configures, builds and passes all tests on a machine without SQLite development files.
- [ ] Schema initialization can run more than once without errors or data loss.
- [ ] A saved summary is read back correctly after the process restarts.
- [ ] Multiple summaries are retrieved in a deterministic, documented order, and a limit is respected.
- [ ] Every statement that uses external values uses bound parameters.
- [ ] Database errors (for example an unwritable path or a corrupt file) produce a clear error and a nonzero exit, not a crash.
- [ ] Connections and statements are released on every path, including errors (RAII owners; checked with Valgrind or tests).
- [ ] Tests use a temporary database and pass under `ctest`; the database file is ignored by Git.

## Validation
Build twice in clean directories, with the option on and off. Run the tests, then run LogGuard twice with
persistence enabled and inspect the stored rows with the `sqlite3` tool. Run the persistence tests under Valgrind
in the VM.

## Engineering Decisions
- The repository interface: a concrete class vs. an abstract interface. Introduce an interface only if a real
  second implementation or a test double needs it.
- How the optional dependency is isolated in CMake. If it establishes the pattern for optional integrations,
  record it in ADR 0006 together with M20.

## Estimated Effort
- Learning: 3–4 hours
- Implementation: 4–6 hours
- Testing and documentation: 2–3 hours

## Learning Resources
<!-- Added by the developer. -->

## Personal Notes
<!-- Added by the developer. -->
