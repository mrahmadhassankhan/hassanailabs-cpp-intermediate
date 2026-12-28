# Exercise 5 hints

1. TODO 1: in the initialiser list, replace `scores_(other.scores_)` with `scores_(new float[other.size_])`, so the
   copy gets its own block. Then, in the body, copy the scores:
   `for (int i = 0; i < size_; i++) scores_[i] = other.scores_[i];`.
2. TODO 2 is one line that compares two addresses: `if (this == &other) return *this;`. For TODO 3, use a local
   pointer: `float* fresh = new float[other.size_];`, copy `other.scores_[i]` into `fresh[i]` in a loop, then
   `delete[] scores_;`, `scores_ = fresh;` and `size_ = other.size_;`.
3. TODO 4: `ScoreList out = *this;` calls your copy constructor, so `out` has its own block. Multiply
   `out.scores_[i]` by `k` in a loop (a member function may use the private members of another object of its own
   class) and `return out;`. If the check still says "double free", TODO 1 is not finished yet.
