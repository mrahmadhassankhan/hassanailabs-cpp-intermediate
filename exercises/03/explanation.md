# Exercise 3 explained

`add` returns `TokenStats&`, a reference to the object, and its last line is `return *this;`. `this` is a pointer to
the object `add` was called on, so `*this` is that object itself. Because it is returned by reference, no copy is
made, and `s.add(10).add(20).add(30)` runs all three calls on `s`. That is method chaining.

`total`, `average` and `over_limit` end in `const`: they promise to only read the object, so they work on a
`const TokenStats&` view and on a `const TokenStats` object. `total` still changes `total_calls`, which is allowed
only because that member is `mutable`: a counter like this is "bookkeeping", not part of the object's real value.

`limit` is a `const` data member. It can only be given its value in the constructor's initialiser list
(`: limit(max)`), and nothing can change it later, which is exactly what a token limit should do.

`average` checks `count == 0` first, and uses `static_cast<double>` so that 15 tokens over 2 replies gives 7.5,
not 7.

**Another way:** `average` can be written as one line with the conditional operator:
`return count == 0 ? 0.0 : static_cast<double>(sum) / count;`.
