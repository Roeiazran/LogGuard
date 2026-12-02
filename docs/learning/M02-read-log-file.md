# M02 — Read a log file

**Status:** Done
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
- [x] With the sample file, all lines and a line count of 3 are printed; exit code 0.
- [x] With an empty file, the line count is 0; exit code 0.
- [x] A last line without a trailing newline is printed and counted.
- [x] No path argument (or too many arguments): usage message on `stderr`, nonzero exit code.
- [x] Nonexistent file: an error naming the path on `stderr`, nonzero exit code.
- [x] After the read loop, the stream state is checked so that a failure other than end-of-file is reported on `stderr` with a nonzero exit code. The behavior with a directory path is tested and documented.
- [x] Lines are processed one at a time; the whole file is never stored.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** pass by value, reference and const reference; const correctness and copy overhead;
`std::string` and basic string operations; standard output and error streams; output redirection and buffering;
command-line arguments (`argc`, `argv`) and argument validation; file input with `std::ifstream`; opening files and
`is_open()`; line-by-line reading with `std::getline`; stream state flags (`goodbit`, `eofbit`, `failbit`,
`badbit`); stream conversion to `bool`; distinguishing normal EOF from read failures; RAII and automatic resource
release; process exit codes; empty files, empty lines and final lines without a newline; time and space complexity
of streaming file processing.

**Learning assessment (ChatGPT):** Completed all theoretical lessons and the final assessment, and passed a
supplementary assessment. Initial difficulties with stream states and error handling were addressed through
additional explanations and exercises. Showed enough understanding to begin implementation; practical mastery not yet
verified.

**Areas for practical reinforcement:**
- Correct post-loop stream state validation.
- Consistent separation of standard output and error output.
- Independent handling of file-reading edge cases.
