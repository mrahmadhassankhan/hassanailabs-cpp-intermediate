# Bonus exercise 15: swap two models, with copies and with moves

Write `swap_models.cpp`. Make two models with 10 million floats each (40 MB each):

```cpp
struct Model {
    std::string name;
    std::vector<float> weights;
};
```

1. Swap them with three COPIES: `Model tmp = a; a = b; b = tmp;` and time it with `std::chrono::steady_clock`.
2. Swap them back with three MOVES: `Model tmp = std::move(a); a = std::move(b); b = std::move(tmp);` and time it.
3. Swap them once more with `std::swap(a, b)`, which uses moves for you.

Print the names after each swap and the milliseconds for each. On my machine the copies took tens of milliseconds and
the moves well under one; your numbers will differ, but the ratio is huge. Build with `-O2`.

A solution is in `bonus-solution.cpp`.
