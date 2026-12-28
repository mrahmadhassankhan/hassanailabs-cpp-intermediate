# Bonus exercise 11: one cosine() for every embedding container

Embeddings are lists of floating-point numbers, compared with cosine similarity. They can live in a
`std::vector<float>`, a `std::array<double, 3>` or a `std::deque<float>`. Write `embedding.cpp` with:

- a concept `Embedding<V>` that is true when `V` has a `value_type` that is a floating-point type, `v.size()` that
  converts to `std::size_t`, and `v[i]`. You need the four kinds of requirement inside a requires expression:
  a type requirement (`typename V::value_type;`), a nested requirement (`requires std::floating_point<...>;`),
  a compound requirement (`{ v.size() } -> std::convertible_to<std::size_t>;`) and a simple one (`v[i];`);
- `template <Embedding V> double cosine(const V& a, const V& b)`: the dot product divided by the two lengths, and 0
  when one of the vectors is all zeros.

Use it on `{0.9, 0.1, 0.3}` and `{0.8, 0.2, 0.4}` as `std::vector<float>`, on `{1, 0, 0}` and `{0, 1, 0}` as
`std::array<double, 3>`, and on `{0.5, 0.5}` twice as `std::deque<float>`, then print whether `std::string` and
`std::vector<int>` are Embeddings. It prints:

```
vector<float>:    0.983644
array<double, 3>: 0
deque<float>:     1
Embedding<std::string>:      false
Embedding<std::vector<int>>: false
```

A solution is in `bonus-solution.cpp`. Compile it with `g++ -std=c++20`.
