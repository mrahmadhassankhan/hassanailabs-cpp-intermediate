# Exercise 6 hints

1. `operator+=` changes this object: `prompt_ += o.prompt_;` and `reply_ += o.reply_;`, then `return *this;` (already
   there) gives back a reference to it, like `+=` on ints.
2. `u * n` builds a new Usage: `return Usage(u.prompt_ * n, u.reply_ * n);`. For `n * u`, do not repeat the maths:
   `return u * n;` calls the first operator. Both are friends, so the int can stand on either side.
3. Compare totals: `return total() <=> o.total();` gives less, equal or greater, so `<`, `>`, `<=` and `>=` work and
   `std::sort` can order requests. A hand-written `<=>` does not give `==`: write
   `return total() == o.total();`. In `operator+`, `a` is a copy, so `a += b;` and then `return a;`.
