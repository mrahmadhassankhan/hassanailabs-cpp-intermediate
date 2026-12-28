# Exercise 7 hints

1. The first error says WordCountModel's functions are marked `override` but override nothing. That is because
   Model's functions are not virtual yet. Write `virtual` at the start of lines 15, 16 and 17 (the destructor too:
   `virtual ~Model() = default;`). On lines 23 and 24, write `override` after `const`, before the `{`.
2. An `std::istringstream` reads a string the way `std::cin` reads the keyboard. `in >> word` reads the next word and
   is true while it succeeded, so line 37 can be one loop: `while (in >> word) n++;`. Extra spaces are skipped.
3. In `ask_all`, loop with `for (const Model* m : models)`. Before adding an answer, add `" | "` if `out` is not empty
   yet. Then `out += m->name() + ": " + m->reply(prompt);`. Because the functions are virtual, each model answers in
   its own way. Delete the `(void)` line when you are done.
