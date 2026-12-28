# Exercise 20 hints

1. `get`: look the key up with `auto it = values_.find(key);`. If `it == values_.end()`, the key is not there:
   `return std::nullopt;`. Otherwise `return it->second;`, and the `double` becomes a `std::optional<double>` that
   holds a value.
2. `apply`: make a copy first, `std::map<std::string, double> copy = values_;`, and call `set_one(copy, ...)` for every
   update. If one update throws, the exception leaves `apply` before `values_` was touched, and `copy` is destroyed
   during unwinding. Only when the whole loop is done, `values_.swap(copy);` puts the new values in. `swap` cannot
   throw, so the last step cannot fail halfway.
3. `get_or`: `get(key)` already returns a `std::optional<double>`, so `return get(key).value_or(fallback);` gives the
   value when there is one, and `fallback` when there is not. Remove the `(void)key;` lines when you use `key`.
