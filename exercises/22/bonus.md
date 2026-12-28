# Bonus exercise 22: floats with a magic number

Write `floats_bin.cpp` that saves and loads a `std::vector<float>` like `weights.cpp` in lesson 22, but with one more
check:

- the header holds a magic number `0x464C5431` and the count,
- `std::vector<float> load(std::istream&)` throws `std::runtime_error("bad magic")` when the magic is wrong, and
  `std::runtime_error("short file")` when fewer floats follow than the count says,
- `main` saves `{1.5f, -2.0f, 0.25f}` into a `std::stringstream` opened with `std::ios::binary`, loads it back and prints
  the numbers, then flips the first byte of the file (`text[0] = 'X'` on a copy of `file.str()`) and shows the error
  from loading that, then cuts the last 4 bytes and shows that error too.

It prints:

```
bytes: 20
loaded: 1.5 -2 0.25
error: bad magic
error: short file
```

A solution is in `bonus-solution.cpp`.
