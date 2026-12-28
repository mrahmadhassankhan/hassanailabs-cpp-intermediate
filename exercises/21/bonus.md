# Bonus exercise 21: a vocabulary in a CSV file

A vocabulary maps a word to a token id. Write `vocab_csv.cpp` that:

- keeps a `std::map<std::string, int>` with `hello`, `world` and `cat` (ids 1, 2, 3),
- has `save(const std::map<std::string, int>&, std::ostream&)` that writes one `word,id` line per word,
- has `int load(std::istream&, std::map<std::string, int>&)` that reads `word,id` lines with `getline` and a
  `stringstream`, skips a bad line (no comma, or an id that is not a whole number) with a message such as
  `line 3 skipped: dog,x`, and returns how many words it loaded,
- in `main`, saves the map into a `std::stringstream`, prints the text, then loads
  `"hello,1\nworld,two\ncat,3\nfish\n"` into a new map and prints what it kept.

It prints:

```
cat,3
hello,1
world,2
line 2 skipped: world,two
line 4 skipped: fish
loaded 2 words: cat=3 hello=1
```

A solution is in `bonus-solution.cpp`.
