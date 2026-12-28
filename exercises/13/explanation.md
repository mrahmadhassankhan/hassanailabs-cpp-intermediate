# Exercise 13 explained

All four functions hand a small rule to an algorithm from `<algorithm>`, and the rule is a lambda.

`count_long` uses `std::count_if`, which calls the lambda once for every reply and counts the `true` answers. The
lambda needs `n`, a parameter of the function, so it captures it: `[n]`. A lambda that answers yes or no about one
element is called a **predicate**. `count_if` returns a signed count (`std::ptrdiff_t`), which is why the function
returns `long`.

`rank` uses `std::stable_sort` with a **comparator**: it answers "must `a` come before `b`?". `a.score > b.score` puts
the highest score first. `std::sort` would also order the scores, but it may shuffle replies with equal scores. On
large inputs it really does, and the third check, with 30 replies and only three different scores, catches it.
`stable_sort` keeps equal elements in the order they came in, so a reply that arrived first stays first among equals.

`first_with` uses `std::find_if`, which returns an iterator to the first reply whose text contains `w`, or `r.end()` if
there is none. Never use `*it` or `it->text` before checking it against `end()`: `end()` points one past the last
element. The lambda captures `w` by reference (`[&w]`), which is safe here because the lambda is used and thrown away
inside the function, while `w` is still alive.

`make_filter` returns the lambda, so the lambda lives longer than the function call. That is why `min` is captured
**by value**: the lambda keeps its own copy. With `[&min]` it would keep a reference to a parameter that no longer
exists after `make_filter` returns, a dangling reference. The fifth check changes and destroys the variable it passed
in, and your filter still answers with 0.8. The return type `std::function<bool(const Reply&)>` can hold any callable
that takes a `Reply` and returns a `bool`.

**Another way:** `make_filter` can return `auto` instead of `std::function`. Then the caller gets the lambda's own type,
which is a little faster to call, but you cannot store filters made by different lambdas in one vector. With
`std::function` you can: `std::vector<std::function<bool(const Reply&)>> rules;`.
