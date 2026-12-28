# Exercise 11 explained

`Numeric` is a **concept**: a named rule that the compiler checks for a type, and that is true or false.
`std::integral<T>` and `std::floating_point<T>` are standard concepts from `<concepts>`. Joined with `||`, they accept
every integer type (`int`, `long`, `char`, and also `bool`) and every floating-point type (`float`, `double`).
`&& !std::same_as<T, bool>` takes bool out again, because an average of true and false is rarely what a score means.

`template <Numeric T>` is the short form of `template <typename T> requires Numeric<T>`. The compiler checks the rule
**before** it looks at the body. So `mean(std::vector<std::string>{})` is rejected at the call, with "constraints not
satisfied", instead of failing deep inside the loop. The check's `can_mean<T>` asks the compiler exactly that question:
can this call be made? Without the constraint, the declaration looks fine for any `T`, so the answer would be true.

`mean` starts with `if (v.empty()) return 0.0;`, because dividing by a size of 0 would give a floating-point NaN.
The sum is a `double`, so `mean({3, 5, 4})` is 4 and not a rounded int.

`HasSize` uses a **requires expression**: `requires(const T& x) { x.size(); }` means "for an object x of type T,
the expression `x.size()` compiles". It does not run anything. `std::string` and `std::vector` have `size()`, `int`
does not. A chat app adds up message sizes like `total_size` does, to keep a conversation inside a model's context
limit (real systems count tokens rather than characters, but the idea is the same).

**Another way:** the long form, `template <typename T> requires Numeric<T>`, means exactly the same as `template <Numeric T>`. For a function that takes one value, the abbreviated form is shorter still: `double scaled(Numeric auto x, double f) { return x * f; }` is a template too.
