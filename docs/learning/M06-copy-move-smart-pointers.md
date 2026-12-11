# M06 — Copy, move and smart pointers

**Status:** Implementing
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M03, M05.

### Before implementation
- Copy constructor and copy assignment; shallow vs. deep copy, shown with a class that owns a raw pointer; value vs. reference semantics.
- Move constructor and move assignment; lvalues and rvalues at a practical introductory level; `std::move` as a cast; the state of a moved-from object.
- Rule of Zero, Rule of Three, Rule of Five; their relationship to RAII and resource ownership.
- `std::unique_ptr` and `std::make_unique`; transferring ownership by move; why a `unique_ptr` cannot be copied.
- `std::shared_ptr` and `std::make_shared`; reference counting (`use_count`); `std::weak_ptr` and breaking reference cycles.

### During implementation
- `= default` and `= delete` for special member functions.

## Implementation task
In `exercises/`, write small standalone ownership exercises:
- Compare copying and moving an object that owns a resource.
- Transfer unique ownership.
- Explain a shared-ownership example, including a cycle.

Review LogGuard's value types and keep the Rule of Zero where it is sufficient. Do not add smart pointers to the
application without a genuine ownership need.

## Acceptance criteria
- [ ] A copy/move exercise prints which special member function runs in each case (copy construct, copy assign, move construct, move assign).
- [ ] The deep-copy exercise shows that modifying the copy does not affect the original.
- [ ] A `unique_ptr` exercise transfers ownership by move. An attempt to copy is shown (commented out) with the compiler error explained.
- [ ] A `shared_ptr` exercise shows `use_count` changes. A cycle is broken with `weak_ptr`, and the destructors run.
- [ ] The application contains no new smart pointers without a documented ownership need; its value types follow the Rule of Zero.
- [ ] The application builds and all `ctest` tests pass.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
**Topics studied:** copy constructor and copy assignment; shallow and deep copy; value and reference semantics;
lvalues and rvalues; move constructor and move assignment; self-assignment and self-move assignment; `std::move` and
moved-from objects; Rule of Zero, Rule of Three and Rule of Five; RAII and resource ownership; `std::unique_ptr` and
`std::make_unique`; `std::shared_ptr` and `std::make_shared`; reference counting and circular references;
`std::weak_ptr` and `lock()`; defaulted and deleted special member functions.

**Learning assessment (ChatGPT):** Completed all nine theoretical lessons and the lesson-level assessments. Showed
strong understanding of copy and move semantics, resource management and RAII, and good understanding of smart
pointers and ownership models. Based on theoretical questions and code-tracing exercises; practical mastery not yet
verified.

**Areas for practical reinforcement:**
- Handling self-assignment and allocation failures during deep copying.
- Distinguishing ownership from access to a resource.
- Understanding `std::move` as a cast rather than an ownership transfer.
- Understanding how `weak_ptr::lock()` affects reference counting and behaves after resource destruction.
