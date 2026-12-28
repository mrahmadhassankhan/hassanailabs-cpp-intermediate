# Exercise 23 explained

The work is split into **chunks**, one per thread. `chunk` uses `i * n / parts` for both ends, so every item belongs to
exactly one part, the sizes differ by at most one, and it still works when there are more parts than items (some parts
are empty, which is fine).

`pick_threads` shows two real facts: `std::thread::hardware_concurrency()` may return 0 when the number is not known,
and more threads than cores does not make a sum faster.

In `parallel_sum` every thread writes to **its own slot**, `partial[p]`. Different elements of a vector are different
variables, so no two threads touch the same memory, and no lock is needed. That is the simplest safe way to share the
work: share the input (read only), and give each thread its own output. Lesson 24 shows what goes wrong when two
threads write the same variable.

The lambda captures `p` **by value**. If it captured `p` by reference, the loop would move on to the next `p` while the
thread is still starting, and the thread would read a different part. Capturing `v` and `partial` by reference is fine,
because they live until after the `join` calls. Without `join`, the vector of threads would be destroyed while the
threads are still joinable, and the program would call `std::terminate`.

**Another way:** `std::jthread` (C++20) joins in its destructor, so the explicit `join` loop disappears, but the sum must
then be read only after the pool is destroyed, so the pool needs its own block.
