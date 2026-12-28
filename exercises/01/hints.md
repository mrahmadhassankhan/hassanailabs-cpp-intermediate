# Exercise 1 hints

1. `UsageMeter::record` is a member function defined outside the class, so it can use the private members directly:
   `n_calls++;` counts the call, then `in += tokens_in;` and `out += tokens_out;`.
2. `total` is one line: `return in + out;`. In `average`, first `if (n_calls == 0) return 0;` so you never divide by
   zero, then divide as a double: `static_cast<double>(total()) / n_calls`.
3. `busiest` gets two pointers, so call the member function with the arrow: `b->total()`. Return `b` only when its
   total is strictly larger; otherwise return `a`, which also covers a tie.
