# Exercise 5 explained

`ScoreList` owns a block of floats on the heap: the constructor gets it with `new float[n]{}` and the destructor gives
it back with `delete[]`. The starter's copy constructor copied only the pointer, a **shallow copy**: two lists shared
one block, so a change through one showed in the other, and when both died, the block was deleted twice. That is the
`double free` the check reported, and glibc stopped the program.

- The **copy constructor** builds a new object, so it only has to get its own block and copy every score into it: a
  **deep copy**.
- **Copy assignment** changes an object that already exists, so it has a block to give back. It gets and fills the new
  block first, then deletes the old one, then keeps the new pointer and size. If `new` failed (it throws
  `std::bad_alloc`), the object would still hold its old scores. The test `this == &other` makes `a = a` do nothing.
- `boosted` is `const`: it must not change `*this`. `ScoreList out = *this;` runs the copy constructor, so the changes
  happen in the copy, and returning `out` hands that copy to the caller.

Search engines and AI apps re-weight scores like this all the time (boost recent documents, for example), and they
must never change the original list by accident.

**Another way: copy and swap.** Take the parameter by value, so the copy constructor makes the copy, then swap
(`#include <utility>`):

```cpp
ScoreList& operator=(ScoreList other) {
    std::swap(scores_, other.scores_);
    std::swap(size_, other.size_);
    return *this;      // other dies and deletes our old block
}
```

It needs no self-assignment test, and it reuses the copy constructor and the destructor you already have.
