# Exercise 12 hints

1. `counts_[w]++` adds one to the count of `w`. If `w` is new, `[]` first inserts it with the count 0, so the same
   line works for new and old words. `distinct()` is the number of keys: `counts_.size()`, cast to `int`.
2. `count` is `const`, so use `find` instead of `[]` (which could insert a key):
   `auto it = counts_.find(w);` then `it == counts_.end() ? 0 : it->second`.
3. In `top`, a structured binding walks the map: `for (const auto& [word, n] : counts_) pq.push({n, word});`. Then,
   inside the loop that is already there, add `" "` when `i > 0`, and
   `pq.top().word + ":" + std::to_string(pq.top().count)`. `Entry::operator<` already puts the right entry on top.
