# Bonus exercise 27: a chain of products

Use the `Matrix` of `examples/27/matrix.hpp`. In `chain.cpp`, write `Matrix power(const Matrix& m, unsigned n)` that returns
`m` multiplied by itself `n` times (`power(m, 0)` is the identity, `power(m, 1)` is `m`). Throw `std::invalid_argument`
when `m` is not square.

Then use it on the matrix `{{1, 1}, {1, 0}}`. Its powers contain Fibonacci numbers. Print `power(m, 10)`, and the
error for a `2x3` matrix. It prints:

```
[  89.000  55.000 ]
[  55.000  34.000 ]
error: matrix must be square
```

A solution is in `bonus-solution.cpp`.
