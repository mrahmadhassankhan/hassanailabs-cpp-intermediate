# Exercise 15 hints

1. A move takes over what the other object owns. In the move constructor's initializer list, copy the size and the
   pointer: `size_(other.size_), data_(other.data_)`. For the name, `name_(std::move(other.name_))` moves the string too.
2. After taking the block, the other object must not free it: set `other.size_ = 0;` and `other.data_ = nullptr;`.
   Its destructor then calls `release()`, which does nothing for a null pointer.
3. Move assignment: `if (this == &other) return *this;`, then `release();` (your old block), then the same steal as the
   constructor, then `return *this;`. Add `noexcept` after the closing `)` of BOTH move functions, or the vector keeps
   copying.
