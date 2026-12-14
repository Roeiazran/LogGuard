# M07 — STL, algorithms and log analysis

**Status:** Done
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
- [x] On a committed sample with hand-calculated counts, the INFO, WARN, ERROR, valid, malformed and total counts are correct.
- [x] Alert results: 0 or 1 ERROR → no alert; 2 ERROR → alert; 3 ERROR → alert. Each case is covered by an automated test.
- [x] The summary contains the fields of the example output in `docs/ARCHITECTURE.md` §1.
- [x] Processing is still line by line; no container holds all lines or records.
- [x] The exercise uses at least one STL algorithm with a lambda on a container.
- [x] All `ctest` tests pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** `std::vector`, `std::array`, `std::map` and `std::unordered_map`; size, capacity, memory
allocation and reallocation; container operations, ordering and complexity trade-offs; iterators and range-based
loops; structured bindings; iterator, reference and pointer invalidation; hash collisions and rehashing; lambda
expressions and captures; mutable lambdas and captured variable lifetime; STL algorithms (`std::find_if`,
`std::count_if`, `std::sort`); time and space complexity; amortized complexity; container selection and memory
overhead; streaming vs. batch processing; enum mapping and boundary-value testing.

**Learning assessment (ChatGPT):** Completed all ten theoretical lessons and the lesson-level assessments. Showed
strong understanding of STL containers, their operations and complexity trade-offs, and of streaming processing and
its memory efficiency; good understanding of iterators, lambda expressions and STL algorithms; and sufficient
understanding of enum mapping and boundary-value testing. Based on theoretical questions and code-tracing exercises;
practical mastery not yet verified.
