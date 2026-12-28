# Bonus exercise 12: count letter pairs, the first step of byte-pair encoding

Many real tokenizers build their vocabulary with byte-pair encoding: they count every pair of neighbouring symbols in
a corpus, merge the most frequent pair into one new symbol, and repeat. Write `letter_pairs.cpp` that does the counting step
on this fixed corpus:

```cpp
std::istringstream corpus("low lower lowest newer wider new");
```

- Count every pair of neighbouring letters inside each word in a `std::map<std::pair<char, char>, int>`
  (`"low"` has the pairs `lo` and `ow`).
- Print how many different pairs there are.
- Push every pair into a `std::priority_queue` of a small struct with its own `operator<`: the higher count comes
  first, and equal counts come in alphabetical order. Print the pair that would be merged first, then the top 5.

It prints exactly:

```
11 different pairs
merge first: er
er 3
lo 3
ow 3
we 3
ew 2
```

A solution is in `bonus-solution.cpp`.
