# Exercise 10 hints

1. A default template argument works like a default function argument: `template <typename T = int>`. After that,
   `Window<>` (empty angle brackets) means `Window<int>`.
2. `push` is defined outside the class, so it already has its own `template <typename T>` line and the full name
   `Window<T>::push`. Inside it, `items_.push_back(item);` adds the item at the end. Then compare
   `items_.size()` with `capacity_`: only when it is bigger, `items_.erase(items_.begin());` removes the first (oldest)
   item, and `dropped_++;` counts it.
3. For `contains`, loop over every item with a range for loop: `for (const T& x : items_) if (x == item) return true;`
   and `return false;` after the loop. This works for any `T` that has `==`, such as `int` and `std::string`.
