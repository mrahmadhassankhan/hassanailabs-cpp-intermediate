// Exercise 25: a thread-safe queue of ints for producers and consumers.
//   push(x)  adds a job and wakes ONE waiting consumer
//   pop()    waits until there is a job or the queue is closed.
//            Returns the next job, or std::nullopt when closed and empty.
//   close()  says no more jobs will come, and wakes ALL waiting consumers
//   TODO 1: push: lock, push_back, then notify_one (after the lock is released)
//   TODO 2: pop: wait on cv_ with a predicate, then take the front job
//   TODO 3: close: set closed_ under the lock, then notify_all
// Then run:  python3 check.py
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>

class JobQueue {
public:
    void push(int job) {
        // TODO 1: lock m_, push the job, and after the lock is released call cv_.notify_one()
        (void)job;
    }

    std::optional<int> pop() {
        // TODO 2: std::unique_lock<std::mutex> lock(m_);
        //         cv_.wait(lock, predicate): wait until jobs_ is not empty or closed_ is true
        //         then: empty -> return std::nullopt; else take the front job and return it
        return std::nullopt;
    }

    void close() {
        // TODO 3: set closed_ = true while holding the lock, then cv_.notify_all()
    }

private:
    std::mutex m_;
    std::condition_variable cv_;
    std::queue<int> jobs_;
    bool closed_ = false;
};

int main() {
    JobQueue q;
    std::jthread consumer([&q] {
        long sum = 0;
        while (std::optional<int> job = q.pop()) sum += *job;
        std::cout << "sum " << sum << "\n";
    });
    for (int i = 1; i <= 10; ++i) q.push(i);
    q.close();
}
