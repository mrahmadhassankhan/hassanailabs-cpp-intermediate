# Exercise 16 hints

1. TODO 1: change the member `int* ids_;` to `std::vector<int> ids_;` and delete the line `int size_;`. In the
   constructor's initialiser list, `ids_(n, 0)` makes a vector of `n` ids, all 0. `size()` becomes
   `return static_cast<int>(ids_.size());` (the vector's `size()` is a `std::size_t`, so the cast keeps g++ quiet).
2. TODO 2: delete the destructor line. The compiler writes a destructor, copy functions and move functions for you,
   member by member, and the vector's own versions do the real work. That is the rule of zero. `at(i)` stays exactly
   as it is: `ids_[i]` works for a vector too.
3. TODO 3: inside `ModelHandle`, write `ModelHandle(const ModelHandle&) = delete;` and
   `ModelHandle& operator=(const ModelHandle&) = delete;`. Code that tries to copy a model now fails to compile with
   "use of deleted function", while a reference such as `const ModelHandle& same = model;` still works.
