# Exercise 7 explained

`ask_all` and the checks only hold `Model*` pointers. Without `virtual`, a call through a `Model*` is decided by the
compiler from the pointer's type (static, early binding), so every model would answer `"..."`. With `virtual` on
`name` and `reply`, the call is decided while the program runs, from the real type of the object (dynamic, late
binding): the EchoModel echoes and the WordCountModel counts.

`override` asks the compiler to check that a function really replaces a virtual one in the base. That is why the
starter did not compile: WordCountModel promised to override, and Model had nothing virtual to override. Writing
`override` on EchoModel too means a typo (a missing `const`, a different parameter) becomes an error, not a silent bug.

The destructor must be virtual as well: `delete d;` on a `Model*` that points to a WordCountModel must run
`~WordCountModel` first, then `~Model`. Without it, only `~Model` runs, which is undefined behaviour; the check counts
the derived destructor runs to prove it happened.

`while (in >> word) n++;` counts words because `>>` skips spaces and reads one word at a time, and the stream turns
false at the end of the string.

**Another way:** build `ask_all` with an index loop and add the separator when `i > 0`:
`for (std::size_t i = 0; i < models.size(); i++) { if (i > 0) out += " | "; out += ...; }`.
