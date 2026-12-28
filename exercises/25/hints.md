# Exercise 25 hints

1. `push`: put the lock in its own block, `{ std::lock_guard<std::mutex> lock(m_); jobs_.push(job); }`, and call
   `cv_.notify_one();` after the block. The sleeping consumer then wakes up and can take the lock at once, because you
   are not holding it any more.
2. `pop`: you need `std::unique_lock<std::mutex> lock(m_);` here, not a `lock_guard`, because `wait` has to unlock and
   lock it again. `cv_.wait(lock, [this] { return !jobs_.empty() || closed_; });` sleeps until that is true. After it
   returns, if `jobs_.empty()` the queue was closed: `return std::nullopt;`. Otherwise take `jobs_.front()`, `jobs_.pop()`,
   and return the job.
3. `close`: set `closed_ = true;` inside a locked block, then `cv_.notify_all();`. `notify_all` matters: every waiting
   consumer must wake up and see that the queue is closed, not only one of them.
