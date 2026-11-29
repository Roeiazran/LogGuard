# M07 — STL, algorithms and log analysis

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M05, M06.

### Before implementation
- `std::vector`, `std::array`, `std::map`, `std::unordered_map`: intended use, basic operations, ordering, and lookup/insertion complexity trade-offs.
- Iterators and range-based `for` loops; iterator and reference invalidation (introductory, e.g., `vector` growth).
- STL algorithms such as `std::find_if`, `std::count_if`, `std::sort`; lambda expressions and captures.
- Basic time and space complexity (Big-O) and how to choose a suitable container.

### During implementation
- Mapping an `enum class` value to a container index or key.
- Boundary-value testing.

## Implementation task
Extend the analyzer with per-severity counts and an ERROR alert at a fixed threshold of 2 (alert when the ERROR
count reaches the threshold). Choose a simple representation; there is no need to use every container studied.
Practice algorithms and containers that the streaming implementation does not need in a small separate exercise
in `exercises/`. Add regression tests.

## Acceptance criteria
- [ ] On a committed sample with hand-calculated counts, the INFO, WARN, ERROR, valid, malformed and total counts are correct.
- [ ] Alert results: 0 or 1 ERROR → no alert; 2 ERROR → alert; 3 ERROR → alert. Each case is covered by an automated test.
- [ ] The summary contains the fields of the example output in `docs/ARCHITECTURE.md` §1.
- [ ] Processing is still line by line; no container holds all lines or records.
- [ ] The exercise uses at least one STL algorithm with a lambda on a container.
- [ ] All `ctest` tests pass.
- [ ] In review, the developer justifies the container choice and the incremental processing.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
