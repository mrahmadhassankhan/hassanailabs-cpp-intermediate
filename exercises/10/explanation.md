# Exercise 10 explained

`Window<T>` is a class template: a blueprint. `Window<int>` and `Window<std::string>` are two real classes that the
compiler writes from it. `template <typename T = int>` gives `T` a default type, so `Window<>` means `Window<int>`.
A default template argument is written once, on the class template itself, never again on the member functions.

`push` and `contains` are member functions defined outside the class. Each needs its own `template <typename T>` line
and the full name `Window<T>::push`, because outside the class the compiler must be told which `Window` it belongs to.

`push` adds the new item with `push_back`. If the window still has room (`size() <= capacity_`), it stops there.
Otherwise it erases the first element, the oldest message, and counts it in `dropped_`. A chat app does the same when it
sends a model only the last few messages: the history must fit in the model's context, so the oldest messages go.

`contains` compares each item with `==`. The template does not know what `T` is, so it only works for types that have
`==`. Try `Window<std::vector<int>>`: it still compiles, because vectors have `==` too.

**Another way:** once you meet the STL algorithms in lesson 13, `contains` becomes one line with `std::find` from
`<algorithm>`: `return std::find(items_.begin(), items_.end(), item) != items_.end();`.
For a big window, a `std::deque` would also be faster than a vector, because erasing the first element of a vector
moves every other element; the containers lesson (lesson 12) shows it.
