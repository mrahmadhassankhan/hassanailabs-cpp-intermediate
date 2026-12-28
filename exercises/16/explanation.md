# Exercise 16 explained

The starter's `TokenBuffer` breaks the rule of three: it has a destructor that frees a raw block, but no copy
constructor and no copy assignment. So the compiler writes copies that copy only the pointer: `copy` and `prompt`
share one block, the change to `copy.at(1)` shows up in `prompt`, and at the end of `main` both destructors free the
same block. The C library stops the program with "free(): double free detected".

You could fix it with the rule of three (lesson 5 wrote those functions for `ScoreList`) or the rule of five. The
solution uses the **rule of zero** instead: the ids live in a `std::vector<int>`, and the class declares no special
member functions at all. The compiler then writes all of them member by member:

- the copy constructor and copy assignment copy the vector, and the vector makes a deep copy of the ids;
- the move constructor and move assignment move the vector, and they are `noexcept`, so a `std::vector<TokenBuffer>`
  moves its elements when it grows (lesson 15);
- the destructor destroys the vector, and the vector frees the ids.

Less code, and nothing to forget. `size_` went too, because the vector already knows its size.

`ModelHandle` is different. Its destructor "unloads" the model (`loaded--`), so a copy would unload the same model
twice and `loaded` would go below zero. A copy of a loaded model makes no sense, so the class is **non-copyable**:
`= delete` on both copy functions turns every copy into a compile error. Declaring the copy functions also means the
compiler writes no move functions, so a `ModelHandle` cannot be moved either. Code that needs the model takes it by
reference.

**Another way:** you could keep the raw block and write all five special member functions yourself: a destructor, a
deep-copy constructor, copy assignment, and two `noexcept` moves that take the pointer and leave the other object
empty. It works, but it is about 30 lines where the rule of zero needs none, and every one of them is a place for a
bug. Write the five only when the class itself must hold a raw resource. In lesson 17, `std::unique_ptr` gives you a
member that owns a heap object and moves but cannot be copied, which is often exactly what a class like `ModelHandle`
needs.
