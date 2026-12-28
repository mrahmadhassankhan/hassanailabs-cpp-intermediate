# Bonus exercise 25: many requests with std::async

Write `batch_async.cpp`. A function `std::string answer(int id)` returns `"answer " + std::to_string(id)` and throws
`std::runtime_error("bad request 4")` when `id == 4`. Start `answer(1)` to `answer(6)` with `std::async`, collect the
futures in a `std::vector<std::future<std::string>>`, and then call `get()` on each in order. For a failed request print
`request 4 failed: bad request 4` instead of stopping. It prints:

```
answer 1
answer 2
answer 3
request 4 failed: bad request 4
answer 5
answer 6
```

A solution is in `bonus-solution.cpp`.
