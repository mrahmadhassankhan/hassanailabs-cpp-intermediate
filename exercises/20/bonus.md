# Bonus exercise 20: reading a model's scores, with errors as values

A model wrote one line per label: the label, a space, and a score. Some lines are broken. Write `scores.cpp` with:

- `struct Score { std::string label; double value; };`
- `enum class LineError { ok, empty, no_space, bad_number };`
- `LineError parse_line(const std::string& line, Score& out)`: returns the reason when the line is broken, and fills
  `out` only when it is `ok`. Use `std::stod` for the number, and turn its exception into `LineError::bad_number`
  (also when text is left after the number).
- `std::optional<Score> try_parse(const std::string& line)`: calls `parse_line` and returns `std::nullopt` for any
  broken line.

In `main`, parse these lines: `"cat 0.91"`, `""`, `"dog"`, `"bird high"`, `"fish 0.12"`. Print each good score, and
for each broken line its number and the reason. Then use `try_parse` and `value_or` to print the best score, or
`none` when no line was good. It prints:

```
cat 0.91
line 2 skipped: empty
line 3 skipped: no_space
line 4 skipped: bad_number
fish 0.12
good lines: 2 of 5
best: cat 0.91
```

Which style fits each part? `parse_line` returns an error code because the caller wants to know the reason for every
line, right here. `try_parse` returns an optional for code that only needs "a score, or nothing".

A solution is in `bonus-solution.cpp`.
