# Bonus exercise 28: the best of five

Timings jump around. In `best.cpp`, use `matmul_ikj` from `examples/28/fast.hpp` and write
`template <typename F> long long best_of(int runs, F f)` that runs `f` `runs` times and returns the **smallest** time in
milliseconds. Print the best of 5 for a 300 x 300 product, and also print the slowest of the 5 to see how much the
runs differ.

Why the minimum? Noise from other programs only ever makes a run slower, never faster, so the fastest run is the closest to
the truth. A solution is in `bonus-solution.cpp`.
