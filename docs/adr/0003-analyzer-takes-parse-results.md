# 0003 — The analyzer receives parse results, not raw lines

**Status:** Accepted
**Date:** 2026-12-10
**Milestone:** M05

## Context
M05 moves the valid and malformed counts out of the CLI's read loop and into an `Analyzer` class. The class needs a
way to learn the outcome of each line. `parseLine` already returns `std::optional<LogRecord>`, where an empty value
means the line is malformed. M07 will extend the analyzer with per-severity counts, which need the record itself.

## Decision
`Analyzer` has one method that changes its state, `add(const std::optional<LogRecord>& record)`. It counts a record as
valid and an empty value as malformed. The CLI reads each line, calls `parseLine`, passes the result to the analyzer
and prints the record. The analyzer doesn't parse, read files or print.

Only the valid and malformed counts are stored. The total is calculated from them, so the three numbers can't
disagree.

## Alternatives considered
- **Separate `addValid()` and `addMalformed()` methods.** This is the simplest interface, but every caller has to pick
  the right method, and the analyzer never sees the severity that M07 needs.
- **A method that takes the raw line and calls `parseLine` itself.** Callers would have less to do, but the class
  would both parse and count, and its tests would depend on the parser being correct.

## Consequences
- Analyzer tests pass in records and `std::nullopt` directly, so a parser bug can't make them fail.
- M07 can add severity counts inside `add` without changing its signature or its callers.
- `analyzer.hpp` uses `LogRecord`, so the `analyzer` library depends on `parser` and links it as `PUBLIC` (see
  [0001](0001-shared-parser-library.md)).
- The CLI is responsible for connecting the parser to the analyzer, and must pass on every result, including the
  malformed ones.
