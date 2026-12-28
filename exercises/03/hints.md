# Exercise 3 hints

1. Inside a member function you can use the members directly: `sum += tokens;` and `count++;` change the object the
   function was called on. `return *this;` is already there: `this` points to the object, `*this` is the object.
2. `total()` is `const`, but `total_calls` is declared `mutable`, so `total_calls++;` is allowed in it. Then
   `return sum;`.
3. For `average()`: `if (count == 0) return 0;` first (no division by zero). Then turn one side into a double before
   dividing, or `20 / 3` would be integer division: `return static_cast<double>(sum) / count;`. `over_limit()` is
   one line: `return sum > limit;`.
