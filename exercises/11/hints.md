# Exercise 11 hints

1. A concept is a yes-or-no question about a type, built from other yes-or-no questions with `||` (or), `&&` (and)
   and `!` (not). "An integer or a floating-point type" is `std::integral<T> || std::floating_point<T>`. Put it in
   brackets, then add `&& !std::same_as<T, bool>` to leave bool out (bool counts as an integer type in C++).
2. For `mean`, change `template <typename T>` to `template <Numeric T>`. That is all the constraint needs. In the body:
   `if (v.empty()) return 0.0;` first, then add every item into a `double sum` with a range for loop, and return
   `sum / v.size()`.
3. A requires expression lists code that must compile: `requires(const T& x) { x.size(); }`. Write it after
   `concept HasSize =` and end the line with `;`. Then `HasSize<std::string>` is true and `HasSize<int>` is false,
   and `total_size` compiles for a vector of strings.
