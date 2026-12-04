# M03 — Memory, lifetime and RAII

**Status:** Done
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
- [x] The exercise lives under `exercises/` and is not part of the `logguard` executable.
- [x] The exercise output shows when automatic and dynamic objects are constructed and destroyed, including destruction order at scope exit.
- [x] The exercise shows an RAII object releasing its resource on scope exit, including through an early `return`.
- [x] The exercise contains no leaks: every `new` has a matching `delete`, or the exercise explains a deliberate leak.
- [x] The reader still has no manual `new`/`delete`; any change to it is justified in the commit message.
- [x] All M02 checks still pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** scope, object lifetime and storage duration (automatic, dynamic, static); the stack/heap
model; pointers, references, dereferencing, `nullptr` and pointer aliasing; ownership, borrowing and ownership
transfer; `new`/`delete` and `new[]`/`delete[]`; memory leaks, dangling pointers, dangling references,
use-after-free and double delete; return by value vs. return by reference, and references to pointers;
constructors, destructors and member initializer lists; reverse destruction order and nested scopes; RAII and
deterministic cleanup, including early returns; object lifetime tracing with constructor and destructor output; RAII
in standard library objects (`std::ifstream`, `std::string`).

**Learning assessment (ChatGPT), initial:** Completed all theoretical lessons, the final assessment and
supplementary assessments. Showed understanding of memory allocation, ownership, pointer semantics and common
memory errors. Initial difficulty distinguishing object lifetime from resource lifetime was addressed through
targeted explanations and additional exercises. Areas flagged for reinforcement: object vs. managed-resource
lifetime; RAII cleanup depending on the owner's destruction; no automatic destruction for objects held only by raw
pointers; multiple leaks when a dynamically allocated RAII owner is abandoned; returning a pointer by value vs.
returning a reference; verifying destruction order through traces; preferring automatic over unnecessary manual
allocation.

**Learning assessment (ChatGPT), updated:** Additional advanced exercises showed significant improvement in the
previously identified weak areas: independent reasoning about multiple dynamic allocations, nested resource
ownership, ownership transfer and RAII cleanup conditions; correctly distinguishing returning pointers by value from
returning references; appropriate judgment in choosing automatic over unnecessary dynamic storage. An optional
combined assessment was not taken. Ready for implementation; practical mastery not yet verified.

**Remaining areas for practical reinforcement:**
- Borrowing through reference members and lifetime dependencies between objects.
- Accurate allocation and deallocation accounting in more complex execution paths.
