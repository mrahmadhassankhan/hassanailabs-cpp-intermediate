# Exercise 17 explained

The `Router` owns its models: each one lives on the heap, owned by exactly one `std::unique_ptr` in the vector. The
router has no destructor and no `delete`: when it is destroyed, the vector destroys its unique_ptrs, and each one
deletes its model. `Model::alive` going back to 0 proves that nothing leaked. The `virtual` destructor of `Model`
matters: the unique_ptrs delete through a `Model*`, so without it the derived part would not be destroyed properly.

`add` takes its `unique_ptr` by value, so the caller must hand ownership over (`std::make_unique<EchoModel>()` is a
temporary, which moves by itself; a named pointer needs `std::move`). Inside, `std::move(m)` passes it on into the
vector.

`ask` only borrows the models, so it loops by `const` reference and never touches ownership. `take` is the opposite:
it moves the model out of the vector into a local `unique_ptr`, erases the empty slot, and returns the local one.
Ownership moves from the router to the caller, and the model is not copied or deleted on the way.

**Another way:** use `std::find_if` with a small lambda (lesson 13) to find the position, then move and erase:
`auto it = std::find_if(models_.begin(), models_.end(), [&](const auto& m) { return m->name() == name; });`.
