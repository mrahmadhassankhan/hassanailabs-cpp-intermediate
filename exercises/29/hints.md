# Exercise 29 hints

1. `relu`: `x > 0.0 ? x : 0.0`.
2. `sigmoid`: `1.0 / (1.0 + std::exp(-x))`. Check: `sigmoid(0)` must be exactly `0.5`.
3. `layer_forward`: `out` has one number for each neuron, which is `b.size()`. Start `out` as a copy of `b` (that adds the
   bias), then for every neuron `j` and every input `i` add `x[i] * w[i][j]`. Note the index order: `w[i][j]` means input `i`,
   neuron `j`, so the matrix is `in x out`.
4. `random_weights`: create the `std::mt19937 gen(seed);` **inside** the function. The same seed then always starts the
   generator at the same place, so the same numbers come out. Then fill a vector with `dist(gen)`.
