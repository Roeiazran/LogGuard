# M01 — Project setup and first executable

**Status:** Implementing
**Estimated duration:** 1–2 days

## Learning topics

### Before implementation
- C++ program structure (brief review if familiar): `main` and its return value, basic types (`int`, `double`, `bool`, `char`), variables and initialization, `if`/`else`, `for`/`while`, simple functions, printing with `std::cout`.
- How source code becomes an executable (conceptual): preprocessing (`#include`), compilation into object files, linking into an executable; declarations vs. definitions; what a header file is for.
- Compiler vs. linker vs. build system: what each one does and how CMake relates to the compiler.
- Basic CMake: `CMakeLists.txt`, `cmake_minimum_required`, `project`, setting a required C++ standard (`CMAKE_CXX_STANDARD`, `CMAKE_CXX_STANDARD_REQUIRED`), `add_executable`; configure step vs. build step from the command line; out-of-source build directories.

### During implementation
- Checking that the installed compiler and CMake versions support C++20.
- Basic Git: `init`, `status`, `add`, `commit`, connecting a GitHub remote, `push`; writing a `.gitignore` that excludes build output.

## Implementation task
Create a minimal C++ executable that prints the name "LogGuard" and a short usage message. Configure and build it
with CMake using an out-of-source build directory. Add a minimal README and a `.gitignore`. Do not create unused
directories or libraries.

## Acceptance criteria
- [ ] From an empty build directory, configure and build succeed from the command line with no errors.
- [ ] Running the executable prints "LogGuard" and a usage line, and exits with code 0.
- [ ] `CMakeLists.txt` requires C++20.
- [ ] After building, `git status` shows no build artifacts (the build directory is ignored).
- [ ] README states what the project is and lists the exact configure, build, and run commands.
- [ ] No unused directories, libraries, or files exist.
- [ ] The first commit is pushed to GitHub.
- [ ] In review, the developer explains how source code becomes an executable and reproduces the build without notes.

## Learning resources
- LearnCpp: https://www.learncpp.com/
- CMake Tutorial: https://cmake.org/cmake/help/latest/guide/tutorial/index.html
- Pro Git, 2.1 Getting a Git Repository: https://git-scm.com/book/en/v2/Git-Basics-Getting-a-Git-Repository

## Personal notes
**Topics studied:** C++ program structure; namespaces and scope resolution; variable initialization and narrowing
conversions; basic output streams; declarations and definitions; translation units; compilation and linking;
header dependencies and incremental builds; compiler, linker and build-system responsibilities; basic CMake
configuration and targets; the configure/build/run workflow; out-of-source builds; Git fundamentals; GitHub
remote repositories; staging, commits and pushing; `.gitignore`.

**Learning assessment (ChatGPT):** Completed the theoretical lessons, the final assessment and a supplementary
assessment, and showed enough understanding to begin implementation. Practical mastery not yet verified.

**Areas for practical reinforcement:**
- Header dependencies and translation units.
- Distinguishing compilation errors from linking errors.
- The separation between CMake and the compiler.
- Independently configuring, building and publishing a C++ project.
