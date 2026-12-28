# Exercise 25 explained

A consumer that waits by looping (`while (empty) {}`) burns a whole core doing nothing. A **condition variable** lets it
sleep until another thread says "something changed". `cv_.wait(lock, predicate)` does three things: it unlocks the mutex
and sleeps, and when it is woken it locks the mutex again and checks the predicate. If the predicate is false, it goes
back to sleep. That check also protects against **spurious wake-ups**, which the system is allowed to cause.

This is why `pop` uses `std::unique_lock`: it can be unlocked and locked again in the middle, which `std::lock_guard`
cannot. The predicate is `!jobs_.empty() || closed_`: wake up when there is work, or when no more work will ever come.

`push` calls `notify_one`: one new job needs only one consumer. `close` calls `notify_all`, because every sleeping
consumer must learn that the queue is closed. Without it, a consumer would sleep forever and `join` would hang.

After `close`, jobs already in the queue are still delivered: `pop` only returns `std::nullopt` when the queue is closed
**and** empty. The return type `std::optional<int>` (lesson 20) says "a job, or nothing more" without a magic number.

The notify happens after the lock is released, so the woken thread does not wake up only to block on the mutex again.

**Another way:** put the notify inside the locked block. It is also correct, only a little less efficient.
