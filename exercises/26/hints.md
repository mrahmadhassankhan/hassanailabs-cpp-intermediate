# Exercise 26 hints

1. The list constructor: the first line `cols_ = rows.size() == 0 ? 0 : rows.begin()->size();` is the length of the first
   row. Then `for (const auto& row : rows)`: if `row.size() != cols_` throw `std::invalid_argument("rows have different lengths")`,
   else `data_.insert(data_.end(), row.begin(), row.end());` appends the row to the flat vector.
2. `operator()`: start with `if (r >= rows_ || c >= cols_) throw std::out_of_range("index outside the matrix");` and then
   `return data_[r * cols_ + c];`. Copy the whole function and add `const` after the parameter list, and `const` in front
   of `double&`: that is the version for a `const Matrix`.
3. `identity`: `Matrix m(n, n);` is all zeros. A loop `for (std::size_t i = 0; i < n; ++i) m(i, i) = 1.0;` sets the
   diagonal. `return m;`.
