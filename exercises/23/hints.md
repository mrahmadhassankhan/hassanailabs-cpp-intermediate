# Exercise 23 hints

1. `chunk`: part `i` of `parts` starts at `i * n / parts` and ends at `(i + 1) * n / parts`. Part `i + 1` starts exactly
   where part `i` ends, so nothing is skipped or counted twice. With 10 items and 3 parts you get 0-3, 3-6, 6-10.
2. `pick_threads`: first `if (hardware == 0) hardware = 1;`. Then you want `min(wanted, hardware)`, but never less than 1:
   `std::max(1u, std::min(wanted, hardware))`. The `u` makes `1u` an `unsigned`, like the other two.
3. `parallel_sum`: make `std::vector<long long> partial(parts, 0);` and a `std::vector<std::thread> pool;`. In a loop over
   `p`, `pool.emplace_back([&v, &partial, parts, p] { ... });`. Inside, get `auto [begin, end] = chunk(...)` and set
   `partial[p]` to the sum of `v` from `begin` to `end` (`std::accumulate` with `0LL`). Capture `p` by value: the loop
   variable changes while the thread runs. After the loop, `join()` every thread, then add up `partial`.
