# Exercise 20 explained

`get` answers a question whose honest answer is sometimes "there is no such setting". Returning `std::optional<double>`
says that in the type: the caller cannot forget that the value may be missing, and no special number like `-1` has to
mean "missing" (which would be wrong anyway: `-1` could be a real value one day). `return std::nullopt;` makes an empty
optional, and `return it->second;` makes one that holds the value.

`apply` gives the **strong guarantee**: either every update is applied, or none is. The trick is copy and swap. All
the work that can throw (`set_one` throws `std::invalid_argument`) is done on a copy. If anything throws, `values_` has
not changed at all, and the copy is destroyed while the exception unwinds the stack. When the loop finishes,
`values_.swap(copy)` exchanges the two maps. `std::map::swap` only exchanges a few internal pointers, so it is fast
and `noexcept`: the one step that changes the object cannot fail. The old values end up in `copy`, which is destroyed
when `apply` returns.

The starter's version changed `values_` directly. With the batch `temperature 1.5, colour 1, top_p 0.5` it set the
temperature to 1.5, then threw on `colour`: the object was still valid (the basic guarantee) but half changed, which
is exactly what a model's settings must never be.

`get_or` shows `value_or`: one call that gives the value or a fallback, with no `if`.

**Another way:** validate first, change second. Loop over the updates once and only check them (is the key known, is
the value not negative), throwing on the first bad one; then loop again and set them, knowing nothing can throw. That
also gives the strong guarantee without a copy, but only while the checks and the changes stay in step. Copy and swap
stays correct even when `set_one` gains new rules later.
