# Exercise 2 explained

The real work happens in one constructor, `ChatSession(const std::string& m, int b)`. Its initialiser list builds
`model` and `budget` with their values straight away, and its body applies the one rule: a negative budget becomes 0.
Because the other constructors delegate to it, that rule lives in one place, and no session can ever start with a
negative budget.

`ChatSession()` delegates with `"tiny"` and `100`. The `initializer_list` constructor delegates to `ChatSession()`
(so it gets the same model and budget) and then copies each opening message into the vector. Braces with strings,
`ChatSession s{"Hi"}`, choose the `initializer_list` constructor, even for one string.

The destructor runs automatically every time a session dies: at the closing brace of the block for `a` and `b`, and at
`delete p` for the session on the heap. That is why `sessions_closed` is 3 in the last test. You never call
`~ChatSession()` yourself. A chat server can count closed sessions like this, or save each one's history to a file in
its destructor.

**Another way:** instead of delegating, give the members default member initialisers in the class,
`std::string model = "tiny";` and `int budget = 100;`, and make the default constructor `ChatSession() = default;`.
The `initializer_list` constructor then needs no delegation at all. It is shorter, but the two-parameter constructor
still needs its own check for a negative budget.
