# Bonus exercise 9: softmax for any score type

A language model gives one score (a logit) for each word it could say next. Softmax turns those scores into
probabilities that add up to 1: `p[i] = exp(s[i]) / (exp(s[0]) + exp(s[1]) + ...)`.

Write `softmax.cpp` with two function templates:

- `std::vector<double> softmax(const std::vector<T>& scores)` for any number type T;
- `void show(const std::vector<std::string>& words, const std::vector<T>& scores)` that prints each word with its
  probability, rounded to 3 decimal places.

Call `show` twice: with the `double` logits `{2.0, 1.0, 0.1}` for the words "cat", "dog", "fish", and with the `int`
scores `{3, 3, 1}` for "yes", "no", "maybe". It prints exactly:

```
cat 0.659
dog 0.242
fish 0.099
yes 0.468
no 0.468
maybe 0.063
```

Hint: `std::exp` is in `<cmath>`, and `std::cout << std::fixed << std::setprecision(3)` (from `<iomanip>`) rounds to
3 decimal places. A solution is in `bonus-solution.cpp`.
