# Exercise 1 explained

The class lists its member functions (`record`, `total`, `average`) and the definitions come after it, each one
written as `UsageMeter::name`. The `UsageMeter::` part says "the function that belongs to UsageMeter", so the body
may use the private members `n_calls`, `in` and `out`. Without it, `total` would be a new free function and g++ would
say that `in` was not declared in this scope.

`record` updates all three members, so they always agree. `average` checks for zero calls first, and casts to
`double` before dividing; `100 / 3` with two ints would give `33`, not `33.33333333`.

`busiest` takes two pointers. `b->total()` is the same as `(*b).total()`: follow the pointer, then call the member
function. It returns one of the two addresses it was given, never a copy, so the caller can keep using the arrow on
the result: `busiest(&x, &y)->calls()`. Using `>` (not `>=`) returns `a` on a tie. Apps that call AI models keep a
meter like this per user or per feature to see where their tokens go.

**Another way:** take references instead of pointers, `UsageMeter& busiest(UsageMeter& a, UsageMeter& b)`, and call
it as `busiest(x, y).calls()`. A reference can never be null, so it is the better choice when both meters always
exist; a pointer is the choice when "no meter" (`nullptr`) is a possible answer.
