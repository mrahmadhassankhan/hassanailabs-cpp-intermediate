# Exercise 24 explained

`total_ += n` looks like one step, but it is three: read the number, add, write it back. If two threads do it at the same
time, both can read the same old value, and one of the two additions is lost. That is a **data race**, and the starter
shows it: the 8 threads lose most of their counts.

A **mutex** is a lock for a piece of code. `std::lock_guard` locks it in its constructor and unlocks it in its destructor,
which is RAII again (lesson 4): even when the code between throws an exception, the mutex is unlocked. Only one thread at
a time can be between lock and unlock, so the three steps happen without interruption.

`std::atomic<long>` makes the whole read, add and write one **indivisible** step in the hardware, so no mutex is needed.
It is faster for a single counter, but it only protects that one variable. When two variables must change together, like
the two balances in `transfer`, you need a mutex.

`transfer` needs two mutexes. If thread 1 locks `a` and then `b`, while thread 2 locks `b` and then `a`, each can end up
holding one lock and waiting for the other forever: a **deadlock**. `std::scoped_lock` takes both together using a
deadlock-avoiding algorithm, and unlocks both at the end of the function.

**Another way:** `std::mutex` plus `std::lock_guard` could also protect a counter inside `transfer` with one global mutex
for all accounts. It is correct, but all transfers then wait for each other, even between different accounts.
