// Exercise 19: error classes for a practice model client.
//   ApiError(status, text) is given: what() is "HTTP <status>: <text>"
//   TODO 1: RateLimitError(seconds) is an ApiError with status 429 and
//           the text "rate limited"; retry_after() gives the seconds
//   TODO 2: TimeoutError() is an ApiError with status 504, text "timeout"
//   TODO 3: check_status(s) throws RateLimitError(2) for 429,
//           TimeoutError() for 504, ApiError(s, "failed") for any other
//           s of 400 or more, and nothing for a good status
//   TODO 4: describe(s) catches the two new classes, in the right order
// Then run:  python3 check.py
#include <iostream>
#include <stdexcept>
#include <string>

class ApiError : public std::runtime_error {
public:
    ApiError(int status, const std::string& text)
        : std::runtime_error("HTTP " + std::to_string(status) + ": " + text),
          status_(status) {}
    int status() const { return status_; }
private:
    int status_;
};

class RateLimitError : public ApiError {
public:
    // TODO 1: pass 429 and "rate limited" to ApiError
    explicit RateLimitError(int seconds) : ApiError(0, "?"), seconds_(seconds) {}
    int retry_after() const { return seconds_; }
private:
    int seconds_;
};

class TimeoutError : public ApiError {
public:
    TimeoutError() : ApiError(0, "?") {}  // TODO 2: 504, "timeout"
};

void check_status(int status) {
    // TODO 3: throw RateLimitError(2) for 429, TimeoutError() for 504,
    //         and ApiError(status, "failed") for any other status >= 400
    (void)status;
}

std::string describe(int status) {
    try {
        check_status(status);
        return "ok";
    }
    // TODO 4: catch RateLimitError (return "wait 2 s", built from
    //         e.retry_after()) and TimeoutError (return "timeout").
    //         Put both catch blocks here, above the ApiError catch.
    catch (const ApiError& e) {
        return std::string("error: ") + e.what();
    }
}

int main() {
    for (int s : {200, 429, 504, 500})
        std::cout << s << ": " << describe(s) << "\n";
}
