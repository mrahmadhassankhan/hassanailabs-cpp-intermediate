# Exercise 27 hints

1. `operator*`: three loops. `i` goes over the rows of `a`, `j` over the columns of `b`, and `k` over the shared length
   (`a.cols()`, which equals `b.rows()`). `out(i, j) += a(i, k) * b(k, j);`. `Matrix out(a.rows(), b.cols());` starts at zeros,
   so `+=` is safe. Check the shapes first and throw `std::invalid_argument`.
2. `transpose`: the result has `a.cols()` rows and `a.rows()` columns. Two loops over `r` and `c`, and `out(c, r) = a(r, c);`.
3. `add_row`: check `bias.rows() == 1` and `bias.cols() == a.cols()`. Copy `a` into `out`, then `out(r, c) += bias(0, c);` for every
   `r` and `c`. The same bias number is added to a whole column.
