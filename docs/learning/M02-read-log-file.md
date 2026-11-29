# M02 — Read a log file

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M01.

### Before implementation
- Functions: pass by value vs. by reference vs. by `const` reference; when copies happen; basic `const` correctness.
- `std::string` basics; standard output (`std::cout`) vs. standard error (`std::cerr`).
- Command-line arguments: `argc`, `argv`, `argv[0]`, validating the number of arguments.
- `std::ifstream`: opening a file, `is_open()`, reading line by line with `std::getline` in a loop condition.
- Stream state flags (`good`, `eof`, `fail`, `bad`); why `while (!file.eof())` is a common bug; distinguishing normal end-of-file from a read failure after the loop.
- Introductory RAII: a stream closes its file automatically when it goes out of scope.

### During implementation
- Process exit codes: returning 0 vs. nonzero from `main`, `EXIT_SUCCESS`/`EXIT_FAILURE`, checking the exit code in the shell (`echo $?`).
- A last line without a trailing newline.

## Implementation task
Accept a file path as a command-line argument, print the file's lines, and print the total line count. Process
the file one line at a time. Report a missing path argument, a file-open failure, and a read failure. Add a sample
log file (format from `docs/ARCHITECTURE.md` §1).

## Acceptance criteria
- [ ] With the sample file, all lines and a line count of 3 are printed; exit code 0.
- [ ] With an empty file, the line count is 0; exit code 0.
- [ ] A last line without a trailing newline is printed and counted.
- [ ] No path argument (or too many arguments): usage message on `stderr`, nonzero exit code.
- [ ] Nonexistent file: an error naming the path on `stderr`, nonzero exit code.
- [ ] After the read loop, the stream state is checked so that a failure other than end-of-file is reported on `stderr` with a nonzero exit code. The behavior with a directory path is tested and documented.
- [ ] Lines are processed one at a time; the whole file is never stored.
- [ ] In review, the developer explains the references used and when the file is closed.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
