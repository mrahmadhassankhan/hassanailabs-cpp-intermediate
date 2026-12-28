# Exercise 17 hints

1. A `std::unique_ptr` cannot be copied, only moved: `models_.push_back(std::move(m));`. After that line, `m` is
   empty and the vector's element owns the model.
2. In `ask`, loop by reference, because a copy of a `unique_ptr` is not allowed:
   `for (const std::unique_ptr<Model>& m : models_)`. Use the arrow: `if (m->name() == name) return m->reply(prompt);`.
3. In `take`, loop with an index `i`. When `models_[i]->name() == name`, move the pointer out:
   `std::unique_ptr<Model> m = std::move(models_[i]);` (the slot is now empty), then remove the empty slot with
   `models_.erase(models_.begin() + i);` and `return m;`. Returning a local `unique_ptr` moves it to the caller.
