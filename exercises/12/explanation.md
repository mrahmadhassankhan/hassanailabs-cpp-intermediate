# Exercise 12 explained

`TokenCounter` keeps one `std::unordered_map<std::string, int>`: the key is a word, the value is how many times it was
seen. `add_text` splits the text with an `std::istringstream` and runs `counts_[w]++` for every word. The `[]`
operator inserts a missing key with the value 0 first, so new and known words are handled by the same line, and each
lookup is a hash, which takes about the same time however many words are stored.

`count` and `distinct` are `const` member functions, so they cannot use `[]`, which may change the map. `find`
returns an iterator: `end()` means the word is not there, and otherwise `it->second` is its count. `distinct` is the
number of keys, `counts_.size()`.

`top(k)` needs the words in order of frequency, but an `unordered_map` has no useful order. So every word goes into a
`std::priority_queue<Entry>`, a container adapter that always keeps its largest element on top. "Largest" is defined
by `Entry::operator<`: a higher count is larger, and for equal counts the word earlier in the alphabet is larger (the
comparison is `word > o.word` on purpose). The loop then takes the top `k` times, stopping early when the queue is
empty, so `top(10)` on six words gives all six and `top(0)` gives an empty string.

Counting words like this is how a word-level vocabulary is chosen: keep the most frequent words, and map the rest to
an "unknown" token, as the `Vocab` class in the lesson does.

**Another way:** copy the map into a `std::vector<Entry>`, `std::sort` it so that the largest `Entry` comes
first, and take the first `k`. Lesson 13 shows how to give `std::sort` a lambda as the
comparison, which does this in one line. With very many words and a small `k`, `std::partial_sort` (lesson 14) is faster still.
