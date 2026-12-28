# Exercise 15 explained

A `ModelWeights` owns a block of floats on the heap through `data_`. Copying it (lesson 5) means a new block and a
copy of every float. Moving it means handing over the block: the new object takes `other.data_` and `other.size_`,
and the old object is set to `nullptr` and `0`, so its destructor frees nothing. No float is touched, so a move costs
the same for 3 weights or 3 billion. `name_(std::move(other.name_))` moves the string as well, because the string has
its own move constructor.

Move assignment does the same, but the object already exists, so it first checks for self-assignment
(`a = std::move(a)` must not free its own block) and calls `release()` to free its old block. That is why the check
expects `live_blocks` to be 1 after `c = std::move(a)`: c's old block of 2 was freed, and a's block now belongs to c.

`noexcept` promises that the move never throws. `std::vector` relies on it: when it grows, it must bring every element
to a bigger block, and if a move threw halfway it could not undo it. So it uses `std::move_if_noexcept`: without
`noexcept` it copies (7 copies for 5 pushes), with it, it moves (0 copies).

**Another way:** the move constructor can use `std::exchange` from `<utility>`, which sets a new value and returns the
old one: `size_(std::exchange(other.size_, 0)), data_(std::exchange(other.data_, nullptr))`. That takes and empties in
one step. Best of all is the rule of zero (lesson 16): hold the weights in a `std::vector<float>` and write none of the five
functions; the compiler then writes `noexcept` moves for you.
