// Exercise 24: make shared data safe for threads.
//   SafeCounter and AtomicCounter must not lose counts when many threads
//   call add() at the same time. transfer() moves money between two
//   accounts and must not break the totals or deadlock.
//   TODO 1: SafeCounter::add locks the mutex (std::lock_guard)
//   TODO 2: AtomicCounter uses std::atomic<long> and fetch_add
//   TODO 3: transfer locks BOTH accounts at once with std::scoped_lock
// Then run:  python3 check.py
#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

class SafeCounter {
public:
    void add(long n) {
        // TODO 1: lock m_ with a std::lock_guard before changing total_
        total_ += n;
    }
    long total() const { return total_; }

private:
    mutable std::mutex m_;
    long total_ = 0;
};

class AtomicCounter {
public:
    // TODO 2: make total_ a std::atomic<long>, and use fetch_add and load
    void add(long n) { total_ += n; }
    long total() const { return total_; }

private:
    long total_ = 0;
};

struct Account {
    std::mutex m;
    long balance = 0;
};

void transfer(Account& from, Account& to, long amount) {
    // TODO 3: lock both mutexes together: std::scoped_lock lock(from.m, to.m);
    from.balance -= amount;
    to.balance += amount;
}

int main() {
    SafeCounter s;
    AtomicCounter a;
    std::vector<std::thread> pool;
    for (int t = 0; t < 4; ++t)
        pool.emplace_back([&] {
            for (int i = 0; i < 100000; ++i) {
                s.add(1);
                a.add(1);
            }
        });
    for (std::thread& t : pool) t.join();
    std::cout << "safe " << s.total() << ", atomic " << a.total() << "\n";
}
