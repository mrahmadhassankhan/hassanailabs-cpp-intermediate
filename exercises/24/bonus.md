# Bonus exercise 24: a thread-safe log

Write `safe_log.cpp` with a class `Log` that has `void add(const std::string& line)` and `std::vector<std::string> lines() const`.
Four threads each add 1000 lines like `thread 2 line 17`. After joining, the log must hold exactly 4000 lines, and for
each thread its own lines must be in order (line 0 before line 1). Protect the vector with a `std::mutex`.

Then compile with `g++ -std=c++20 -g -fsanitize=thread safe_log.cpp -o safe_log` and run it: ThreadSanitizer should print
nothing. Remove the lock, compile again, and read its report.

It prints:

```
4000 lines
every thread's lines are in order: true
```

A solution is in `bonus-solution.cpp`.
