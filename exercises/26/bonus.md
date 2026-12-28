# Bonus exercise 26: row and column access

Extend the `Matrix` of lesson 26 (copy `matrix.hpp` from `examples/26/`) in a file `matrix_rows.cpp`:

- `std::vector<double> row(std::size_t r) const` returns row `r` as a vector (throw `std::out_of_range` for a bad `r`),
- `std::vector<double> col(std::size_t c) const` returns column `c`,
- `double sum() const` returns the sum of all the elements.

In `main`, build `{{1, 2, 3}, {4, 5, 6}}` and print `row 1: 4 5 6`, `col 2: 3 6` and `sum: 21`. Then print what happens for
`row(5)`. It prints:

```
row 1: 4 5 6
col 2: 3 6
sum: 21
row 5: index 5 is outside 2 rows
```

Hint: a row is contiguous in the flat vector, a column is not: its elements are `cols` apart.

A solution is in `bonus-solution.cpp`.
