# Exercise 9 explained

Each function is written once, and the compiler writes a real function for every type it is used with: this is
called instantiation. `argmax(std::vector<float>{...})` deduces `T = float`, and the check's
`argmax(std::vector<std::string>{...})` makes a second version with `T = std::string`. The body only needs `>` to
work on T, so it works for numbers and for strings (where `>` compares alphabetically: "pear" is the largest of
"apple", "pear" and "fig"). In `argmax<double>({1.5, 2.5, 0.5})` the type is given explicitly, so the braces can be
turned into a `std::vector<double>`; without `<double>`, the compiler could not deduce T from a plain brace list.

Greedy decoding in a language model is exactly this: the model gives a score to every word of its vocabulary, and
`argmax` picks the position of the highest one.

`weighted_sum` needs two type parameters because its two vectors may hold different types. With only T, the call
`weighted_sum(std::vector<int>, std::vector<double>)` asks T to be both `int` and `double`, and g++ refuses with
"deduced conflicting types". With `typename U` each vector gets its own type, and `values[i] * weights[i]` uses the
usual arithmetic conversions. A weighted sum is what one artificial neuron computes before its activation.

`fits` has a non-type template parameter: `Budget` is an `int` value fixed when the program is compiled. Every
different budget, `fits<10>`, `fits<9>`, `fits<0>`, is a separate instantiation. Chat apps check a budget like this
to see whether the message history still fits in the model's context.

**Another way:** `fits` could take the budget as an ordinary parameter, `fits(counts, 10)`. That is simpler and lets
the budget change while the program runs; a non-type template parameter is the right choice when the value is fixed
at compile time, like the size in `std::array<int, 5>`.
