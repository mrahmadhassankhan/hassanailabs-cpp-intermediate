# Bonus exercise 3: a batch of prompts

AI services often accept several prompts in one batch. Write `batch.cpp` with a class `Batch`:

- a `const std::string name`, set in the constructor's initialiser list;
- an **array member** `std::string prompts[3]` and an `int used = 0`;
- an `int dropped = 0` that counts the prompts that did not fit;
- `Batch& add(const std::string& p)`: store `p` if there is room, else count it as dropped; return `*this` so calls chain;
- `const` member functions `size()`, `words()` (the number of words in all prompts: count the spaces, plus one per
  prompt) and `print()`.

In `main`, make an **array of two Batch objects**: `Batch jobs[2] = {Batch("morning"), Batch("evening")};`, fill them
with chained calls, and print both. With these calls:

```cpp
jobs[0].add("Summarise this email").add("Translate hello").add("Write a haiku").add("One more");
jobs[1].add("Explain pointers simply");
```

it prints exactly:

```
morning: 3 prompts, 8 words, 1 dropped
  - Summarise this email
  - Translate hello
  - Write a haiku
evening: 1 prompts, 3 words, 0 dropped
  - Explain pointers simply
```

A solution is in `bonus-solution.cpp`.
