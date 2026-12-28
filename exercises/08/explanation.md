# Exercise 8 explained

Writing `= 0` after a virtual function makes it **pure virtual**: it has no body, and every concrete class must
override it. A class with at least one pure virtual function is **abstract**, so `std::is_abstract_v<Tokenizer>` is
`true` and `Tokenizer t;` would not compile. Because `Tokenizer` has only pure virtual functions (and a virtual
destructor), it is an **interface**: a list of promises. `WordTokenizer` and `CharTokenizer` override both functions,
so they are concrete and can be created.

`WordTokenizer::split` reads words with an `std::istringstream`, exactly like `cin >> word`, so two spaces in a row
make no empty token and a text of spaces makes none at all. `CharTokenizer::split` keeps every character that is not
a space as a one-character string. Real AI tokenizers sit between these two: they split text into common pieces of
words, which is why a model's token count is usually larger than its word count.

`count_tokens` and `cheapest` only know `Tokenizer`. They call `split` and `name` through a reference or a pointer,
and, because they are virtual, each call runs the real object's function: this is **programming to an interface**. A new
`BpeTokenizer` could be added tomorrow, and neither function would change. `cheapest` keeps `fewest = -1` as "no count
yet", and replaces the best only when a count is strictly smaller, so on a tie the first tokenizer wins.

**Another way:** start from the first tokenizer instead of `-1`: `best = list[0]->name();
fewest = count_tokens(*list[0], text);` and loop from index 1. It needs a check that the list is not empty first,
which is why the solution uses `-1` as the marker.
