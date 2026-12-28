# Exercise 14 explained

Every function is one algorithm plus a small lambda, and none of them needs a loop you write yourself.

`scale` uses `std::transform`, which reads each score, calls the lambda on it and writes the answer into `out`.
Dividing scores by a temperature before softmax is how language models control randomness: a temperature below 1 makes
the biggest score stand out more, a temperature above 1 makes the scores more even.

`total` uses `std::accumulate` from `<numeric>`. The type of the start value is the type of the running sum, so it must
be `0.0`. With `0`, the sum is an `int`, and 0 + 0.5 is cut back to 0 at every step. The starter's `total({1.5, 2.5})`
gave 3: 0 + 1.5 became 1, then 1 + 2.5 became 3.

`argmax` uses `std::max_element`, which returns an iterator to the first largest value. Subtracting `p.begin()` gives
its position. On an empty vector `max_element` returns `end()`, which must never be read, so the function checks
`empty()` first.

`drop_below` uses `std::erase_if` (C++20), which removes every value the lambda says yes to and shrinks the vector. The
older form is two steps: `auto new_end = std::remove_if(p.begin(), p.end(), pred); p.erase(new_end, p.end());`. The
starter called only `remove_if`: the kept values moved to the front, but the size stayed 5.

`top_k` first fills `ids` with 0, 1, 2, ... using `std::iota`, then sorts only the first `k` positions with
`std::partial_sort`, comparing them by their probability. The rest of `ids` is left in no particular order, which is
fine because `resize(k)` throws it away. For k much smaller than the size, this is much faster than sorting everything:
it is how the top k tokens are picked for top-k sampling.

**Another way:** with C++20 ranges, `std::ranges::partial_sort(ids, ids.begin() + k, std::greater<>(), [&p](int i) {
return p[i]; })` sorts the positions by a **projection**: the last argument turns each position into the value to
compare.
