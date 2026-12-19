# M09 — Interfaces, polymorphism and templates (fundamentals)

**Status:** Done
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M05, M06.

### Before implementation
- Inheritance vs. composition; when each is appropriate.
- Virtual functions, pure virtual functions, abstract classes, `override`; runtime polymorphism through a base reference or pointer.
- Virtual destructors and deleting a derived object through a base pointer; object slicing.
- Function templates and class templates; template instantiation; why template definitions usually live in headers.
- Compile-time vs. runtime polymorphism (introductory).
- When plain functions or value types are preferable to abstractions.

### During implementation
- How virtual dispatch works conceptually (a table of function pointers per class), at an introductory level.

## Implementation task
In `exercises/`, write a small exercise with two interchangeable alert rules, followed by a small generic
function or class template. Compare the solutions with the existing concrete analyzer. Integrate an abstraction
into LogGuard only if a concrete product requirement justifies it; otherwise keep the simple analyzer.

## Acceptance criteria
- [x] Two alert-rule implementations are used through one base-class reference or pointer, and the choice is made at runtime.
- [x] The exercise demonstrates object slicing and explains it in a comment.
- [x] A derived object owned through a base-class `std::unique_ptr` is destroyed correctly (a virtual destructor, with observable output).
- [x] A function or class template is instantiated with at least two different types.
- [x] A short comparison of the exercise with the current analyzer, and the integration decision, is recorded in the personal notes.
- [x] Application behavior is unchanged and all `ctest` tests pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** inheritance and composition; virtual functions and `override`; abstract classes and
interfaces; virtual destructors and object slicing; function and class templates; template instantiation and header
organization; compile-time vs. runtime polymorphism; KISS, DRY and YAGNI.

**Learning assessment (ChatGPT):** Theoretical learning completed; ready for implementation.

**Areas for practical reinforcement:** static vs. dynamic types; object slicing when passing objects by value; safe
polymorphic destruction using `std::unique_ptr`; template argument deduction and instantiation; choosing appropriate
abstractions.

**Integration decision:** Keep the simple analyzer; there is no real requirement for multiple alert rules yet.
