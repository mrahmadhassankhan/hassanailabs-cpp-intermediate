# Bonus exercise 16: a context window with the rule of zero

Write `context.cpp` with a `Context` class that keeps token ids in a `std::vector<int>` and declares **no**
destructor, copy constructor or copy assignment. Give it:

- `void add(int id)` puts an id at the end;
- `void keep_last(int max)` keeps only the newest `max` ids, like a model's context window (do nothing when there are
  `max` or fewer);
- `void print(const std::string& name) const` prints the name and the ids.

In `main`, add the ids 101, 2023, 2003, 1037, 3231, 102 to `full`, copy it into `window`, call `window.keep_last(3)`
and print both. It prints exactly:

```
full:   101 2023 2003 1037 3231 102
window: 1037 3231 102
```

The original keeps all six ids, because the generated copy constructor copies the vector, and the vector makes a deep
copy. A solution is in `bonus-solution.cpp`.
