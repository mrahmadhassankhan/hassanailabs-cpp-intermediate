# Exercise 24 hints

1. `SafeCounter::add`: the line `std::lock_guard<std::mutex> lock(m_);` locks `m_` and unlocks it when `lock` goes out of
   scope, at the closing brace of `add`. Put it before `total_ += n;`. Give the lock a name: a lock without a name is
   destroyed at once and protects nothing.
2. `AtomicCounter`: change `long total_ = 0;` to `std::atomic<long> total_{0};`. Then `add` is `total_.fetch_add(n);` and
   `total` is `return total_.load();`. An atomic needs `#include <atomic>`, which the file already has.
3. `transfer`: `std::scoped_lock lock(from.m, to.m);` as the first line. It locks both mutexes in a safe order, so a
   transfer from a to b and a transfer from b to a at the same time cannot wait for each other forever.
