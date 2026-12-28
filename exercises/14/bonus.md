# Bonus exercise 14: the same scores at three temperatures

Write `temperature.cpp`. Use the eight next-token scores of `examples/14/softmax.cpp`:

```
the -0.6, cat 0.8, sat -1.2, on -1.5, mat 3.1, rug 2.4, sofa 1.9, ran 0.5
```

Write `std::vector<double> softmax(const std::vector<double>& z, double t)` that divides every score by the temperature
`t` and then applies softmax (subtract the largest score, `exp`, divide by the sum), using `std::views::transform`,
`std::ranges::max_element` and `std::accumulate`, and no raw loop for the maths.

For the temperatures 0.5, 1 and 2, print the probability of the most likely token, and how many tokens have a
probability of at least 0.025 (`std::ranges::count_if`). It prints:

```
t = 0.5: top 0.739, 3 tokens at least 0.025
t = 1.0: top 0.495, 5 tokens at least 0.025
t = 2.0: top 0.311, 8 tokens at least 0.025
```

A low temperature gives most of the chance to "mat"; a high one spreads it over more words. A solution
is in `bonus-solution.cpp`.
