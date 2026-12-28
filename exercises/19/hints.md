# Exercise 19 hints

1. A derived class passes values to its base class in the member initialiser list:
   `RateLimitError(int seconds) : ApiError(429, "rate limited"), seconds_(seconds) {}`. `ApiError` then builds the
   message `HTTP 429: rate limited` for you. `TimeoutError` does the same with `504` and `"timeout"`.
2. In `check_status`, test the special statuses first: `if (status == 429) throw RateLimitError(2);`, then 504, and
   only then the general rule `if (status >= 400) throw ApiError(status, "failed");`. 429 and 504 are also 400 or
   more, so the general rule must come last.
3. In `describe`, catch blocks are tried from top to bottom, and the first one that matches wins. A `RateLimitError`
   is also an `ApiError`, so `catch (const RateLimitError& e)` and `catch (const TimeoutError&)` must come before
   `catch (const ApiError& e)`. Build the text with `"wait " + std::to_string(e.retry_after()) + " s"`.
