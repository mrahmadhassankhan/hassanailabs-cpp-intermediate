# Exercise 14 hints

1. `std::transform(first, last, out_first, function)` writes the function's answer for every element, starting at
   `out_first`. Here `out` already has the right size, so `out.begin()` is the place to write. The lambda needs `t`, so
   capture it: `[t](double x) { return x / t; }`.
2. Two lines in the starter are classic bugs, not just empty TODOs. `std::accumulate(..., 0)` adds in `int`, because the
   start value `0` is an `int`: every partial sum is cut to a whole number. Start with `0.0`. And `std::remove_if` only
   moves the kept values to the front: the vector keeps its size until you call `p.erase(new_end, p.end())`. In C++20,
   `std::erase_if(p, lambda)` does both steps.
3. `std::max_element` returns an iterator; `best - p.begin()` turns it into a position (cast it with `int(...)`). For
   `top_k`, sort the **positions**, not the values: `std::partial_sort(ids.begin(), ids.begin() + k, ids.end(), cmp)`
   with the comparator `[&p](int a, int b) { return p[a] > p[b]; }`.
