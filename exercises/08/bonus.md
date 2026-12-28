# Bonus exercise 8: samplers behind an interface

After a model scores every word in its vocabulary, a **sampler** picks the next word. Write `sampler.cpp` with:

- an interface `Sampler` with `virtual std::string name() const = 0;` and
  `virtual std::string pick(const std::vector<Score>& scores) const = 0;`, where `struct Score { std::string word; double score; };`
- `GreedySampler`: picks the word with the highest score
- `SafeSampler`: holds a list of blocked words (given to its constructor) and picks the highest-scoring word that is
  NOT blocked
- `void generate(const Sampler& s, ...)` that only knows `Sampler`: for three steps it picks a word from that step's
  fixed scores and prints the words picked

Use these fixed scores for the three steps (a practice model, no API key):

```cpp
std::vector<std::vector<Score>> steps = {
    {{"the", 0.5}, {"darn", 0.7}, {"a", 0.2}},
    {{"cat", 0.6}, {"dog", 0.3}},
    {{"sat", 0.4}, {"ran", 0.4}, {"dang", 0.9}}};
```

With `SafeSampler` blocking `darn` and `dang`, it prints exactly:

```
greedy: darn cat dang
safe: the cat sat
```

(On a tie, keep the first word.) A solution is in `bonus-solution.cpp`.
