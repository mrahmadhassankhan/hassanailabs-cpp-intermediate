# Exercise 13 hints

1. Every algorithm takes a range first: `r.begin(), r.end()`. Then comes the lambda. A lambda that needs a variable
   from outside, like `n` or `min`, must name it in its capture list: `[n](const Reply& x) { ... }`. Without the capture
   g++ says `'n' is not captured`.
2. `count_if` needs a **predicate**: one `Reply` in, `true` or `false` out (`x.text.size() >= n`). `stable_sort` needs
   a **comparator**: two replies in, `true` when the first one must come before the second (`a.score > b.score`).
   Use `>` for "highest first", never `>=`: a comparator must answer `false` for two equal scores.
3. `find_if` returns an iterator: compare it with `r.end()` before you use it. Write
   `return it == r.end() ? "(none)" : it->text;`. For `make_filter`, capture `min` by value (`[min]`), store the lambda
   in a variable, and `return` it: the `std::function` return type takes it.
