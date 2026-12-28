# Exercise 28 hints

1. `multiply_ikj`: start `c` as `n * m` zeros. The three loops go `i` (rows of `a`), then `p` (the shared length `k`), then `j`
   (columns of `b`). Put `a[i * k + p]` in a variable outside the `j` loop, and add `aip * b[p * m + j]` to `c[i * m + j]`.
   The inner loop now walks along a row of `b` and a row of `c`, both in memory order.
2. `row_range`: `{p * rows / parts, (p + 1) * rows / parts}`. Multiply first, divide after, so nothing is lost when `rows` does not
   divide evenly. The last range always ends at `rows`.
3. `elapsed_ms`: `auto start = std::chrono::steady_clock::now();`, call `f()`, take `stop` the same way, then
   `std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count()`.
