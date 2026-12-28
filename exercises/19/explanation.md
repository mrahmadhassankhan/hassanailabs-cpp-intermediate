# Exercise 19 explained

`ApiError` derives from `std::runtime_error`, so it already has `what()`. Its constructor builds the message once,
from the status and the text, and keeps the status number for code that wants it. `RateLimitError` and `TimeoutError`
derive from `ApiError` and only choose the status and the text; `RateLimitError` also keeps how many seconds to wait.
The result is a small family of classes: every `RateLimitError` is an `ApiError`, and every `ApiError` is a
`std::exception`.

`check_status` turns a status code into the right exception. The order of the `if`s matters: 429 and 504 are tested
before the general `status >= 400` rule, or they would be thrown as plain `ApiError`s.

`describe` catches by `const` reference, the most specific class first. C++ takes the first catch block that matches,
so if `catch (const ApiError&)` came first it would also catch every `RateLimitError` and `TimeoutError`, and the two
blocks below it would never run. (g++ even warns about this: "exception of type RateLimitError will be
caught by earlier handler".) This is how a real model client decides: wait and retry on 429, try again on a timeout,
and give up on anything else.

**Another way:** catch only `ApiError` and look at `e.status()` with a `switch`. That works, but you lose the extra
data of each class (like `retry_after()`), and every new kind of error means editing the `switch`. Catching by type
keeps each decision next to its own class.
