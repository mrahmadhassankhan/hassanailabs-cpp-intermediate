# Exercise 8 hints

1. A pure virtual function has no body: replace `{ return "?"; }` with `= 0;`, so line 17 becomes
   `virtual std::string name() const = 0;`. Do the same for `split` on line 18 (give its parameter the name `text`).
   Once both are pure, `Tokenizer` is abstract and the first check passes.
2. `std::istringstream in(text);` (from `<sstream>`) reads a string the way `cin` reads the keyboard:
   `for (std::string w; in >> w;) tokens.push_back(w);` stops at the end and skips any number of spaces.
   For `CharTokenizer`, `for (char c : text)` visits every character, and `std::string(1, c)` is a string of one character.
3. `count_tokens` returns `int(t.split(text).size())`: it calls `split` through the `Tokenizer` reference, so each
   tokenizer's own `split` runs. In `cheapest`, loop with `for (const Tokenizer* t : list)`, compute
   `int n = count_tokens(*t, text);`, and when `fewest < 0 || n < fewest` store `n` and `t->name()`. Using `<` (not
   `<=`) is what keeps the first tokenizer on a tie.
