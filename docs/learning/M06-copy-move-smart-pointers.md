# M06 — Copy, move and smart pointers

**Status:** Not started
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
- [ ] In review, the developer explains: copy vs. move; why `std::move` does not move anything; why a `unique_ptr` cannot be copied; when shared ownership is appropriate.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
