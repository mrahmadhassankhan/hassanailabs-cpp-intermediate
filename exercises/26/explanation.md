# Exercise 26 explained

A matrix of 2 rows and 3 columns could be a vector of vectors, but every row would then be a separate block somewhere
in memory. One **flat** vector keeps all the numbers in a single block, row after row: this is **row-major** order, the
order C++ arrays use and the order most tensor libraries use. Element `(r, c)` is at index `r * cols + c`: skip `r` whole
rows of `cols` numbers, then `c` more. For `(1, 2)` in a 2x3 matrix that is `1 * 3 + 2 = 5`, the last element.

The list constructor reads the rows one at a time and appends each to `data_`. It takes the number of columns from the
first row and checks every other row against it, so `{{1, 2, 3}, {4, 5}}` cannot produce a matrix with a missing
element.

`operator()` needs **two versions**. The non-const one returns `double&`, so `m(0, 1) = 20` can write. The const one
returns `const double&`, so a `const Matrix` (or a `const Matrix&` parameter) can be read, but not changed. Both check the
range first: `data_[r * cols_ + c]` with an index that is too big would read memory outside the vector, and that is
undefined behaviour, so we throw `std::out_of_range` instead.

`identity` builds the matrix that changes nothing when you multiply by it (lesson 27).

**Another way:** `at()` on the vector already checks one index. It would not catch `c >= cols_` when `r * cols_ + c` still
lands inside the vector, so the explicit check on `r` and `c` is better.
