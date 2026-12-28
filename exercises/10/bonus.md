# Bonus exercise 10: how much do the int8 weights lose?

Quantising is only useful if the weights come back close to the originals. Write `dequant.cpp`. Start from the
`Matrix<T>` template and `quantize` of `examples/10/matrix.cpp`, and add:

- `Matrix<float> dequantize(const Matrix<std::int8_t>& q, float scale)`: each weight is `q.at(r, c) * scale`.
- `float max_error(const Matrix<float>& a, const Matrix<float>& b)`: the largest `std::fabs(a - b)` of all values.

With the same eight weights `{0.12, -0.50, 0.33, 0.90, -0.27, 0.05, -0.81, 0.44}` in a 2 by 4 matrix, print the
weights after the round trip, the largest error, and the memory of a model with 7 billion parameters as float and as
int8 (memory is roughly parameters times bytes per weight). It prints:

```
0.120472 -0.50315 0.333071 0.9
-0.269291 0.0496063 -0.807874 0.43937
max error 0.00314963
7B parameters: 28 GB as float, 7 GB as int8
```

Your digits may differ in the last place on another compiler. Keep the call to `quantize` on its own line before
`dequantize`: in `dequantize(quantize(w, scale), scale)` C++ may read `scale` before `quantize` sets it. A solution is in `bonus-solution.cpp`.
