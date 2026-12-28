# Exercise 9 hints

1. In `argmax`, loop `for (int i = 0; i < static_cast<int>(v.size()); i++)` and update `best` when
   `best == -1 || v[i] > v[best]`. Only `>` is used, so the same code works for `float`, `int` and `std::string`,
   and an earlier position keeps its place on a tie. An empty vector never enters the loop, so `-1` is returned.
2. A template can have several type parameters: `template <typename T, typename U>`. Then write
   `const std::vector<U>& weights`. The compiler deduces T from the first argument and U from the second, so
   `weighted_sum(ints, doubles)` no longer gives "deduced conflicting types". Stop the loop when either vector ends:
   `i < values.size() && i < weights.size()`.
3. A non-type template parameter is a value instead of a type: `template <int Budget>`. Inside the function,
   `Budget` is a constant you can compare with: `return total <= Budget;`. The caller writes the value in angle
   brackets: `fits<10>(counts)`.
