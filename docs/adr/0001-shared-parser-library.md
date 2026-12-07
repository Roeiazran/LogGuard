# 0001 — Build the parser as a shared static library

**Status:** Accepted
**Date:** 2026-12-07
**Milestone:** M04

## Context
M04 isolates line parsing (`parser.hpp` / `parser.cpp`) so that it can be used both by the `logguard` executable
and by a separate parser test executable registered with CTest. Both targets need the compiled parser and the
directory that contains `parser.hpp`.

## Decision
Build the parser once as a CMake library target, `parser` (static by default), and link it from both `logguard`
and `parser_tests`. The library exports its include directory with
`target_include_directories(parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})`, so every target that links `parser` can
`#include "parser.hpp"` without its own include-path settings. Executables link it `PRIVATE`.

## Alternatives considered
- **List `parser.cpp` in each executable.** It's simpler at first, but the file is compiled once per target, the
  source list must be kept in sync by hand, and each consumer needs its own include-path setting.
- **Include the source file directly (`../parser.cpp`).** This bypasses the build system's dependency model, and
  `target_link_libraries` accepts targets, not source files.

## Consequences
- The parser is compiled once, and any new consumer (later the analyzer and its tests) links one target.
- The include path is declared once, on the library, and passed on through `PUBLIC`.
- The layout leaves room for M05, which may move sources into `src/` and `include/` and split further libraries,
  without changing how consumers link.
- The parser's header is its public interface. Helpers that are private to `parser.cpp` stay in an anonymous
  namespace.
