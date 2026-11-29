# M03 — Memory, lifetime and RAII

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M02.

### Before implementation
- Scope and object lifetime; automatic, dynamic and static storage duration; the common stack/heap mental model.
- Pointers: address-of (`&`), dereference (`*`), `nullptr`; pointers vs. references.
- Ownership vs. borrowing: who is responsible for destroying an object.
- `new`/`delete` fundamentals; memory leaks, dangling pointers, use-after-free, double delete.
- Dangling references (for example, returning a reference to a local variable).
- Constructors and destructors (introductory); destruction order at scope exit; RAII and deterministic cleanup, including on early `return`.

### During implementation
- Observing lifetimes by printing from constructors and destructors.
- How `std::ifstream` applies RAII in the existing reader.

## Implementation task
In `exercises/`, outside the production executable, write a small exercise that compares automatic and dynamic
objects and demonstrates RAII cleanup. Review the reader's resource ownership and change it only if a real issue
exists. Do not replace `std::ifstream` with manual allocation.

## Acceptance criteria
- [ ] The exercise lives under `exercises/` and is not part of the `logguard` executable.
- [ ] The exercise output shows when automatic and dynamic objects are constructed and destroyed, including destruction order at scope exit.
- [ ] The exercise shows an RAII object releasing its resource on scope exit, including through an early `return`.
- [ ] The exercise contains no leaks: every `new` has a matching `delete`, or the exercise explains a deliberate leak.
- [ ] In review, the developer finds and explains a dangling reference or pointer in a short code snippet.
- [ ] The reader still has no manual `new`/`delete`; any change to it is justified in the commit message.
- [ ] All M02 checks still pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
