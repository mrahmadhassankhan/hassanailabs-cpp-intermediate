# Exercise 4 explained

`Reservation` is an RAII class: its constructor acquires a resource (tokens from a shared `Budget`) and its destructor
releases it (the tokens that were not used). Because destructors run at the closing brace, after a `return`, and while
an exception unwinds the stack, the budget can never lose tokens, even when the model call in the middle throws. This
is how an app can share one token budget between many model calls without counting by hand.

If `take` throws in the constructor, the `Reservation` never existed: its destructor does not run, which
is right, because nothing was taken.

The copy operations are deleted because two copies would both give the same tokens back in their destructors, and the
budget would grow out of nothing. One resource, one owner. (The copy assignment was already deleted by the compiler,
because the class has a reference member, `Budget& budget_`; deleting it yourself says so clearly.)

`use` checks first and changes second, so when it throws, `used_` is exactly as it was. Lesson 20 gives this promise a name: the strong guarantee.

**Another way:** keep a `bool released_` and add a `release()` member that gives the tokens back early, so a caller can
return tokens before the end of the block; the destructor then gives back only if `released_` is still false.
