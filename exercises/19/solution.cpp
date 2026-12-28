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
    // status 429, text "rate limited", plus the seconds to wait
    explicit RateLimitError(int seconds) : ApiError(429, "rate limited"), seconds_(seconds) {}
    int retry_after() const { return seconds_; }
private:
    int seconds_;
};

class TimeoutError : public ApiError {
public:
    TimeoutError() : ApiError(504, "timeout") {}
};

void check_status(int status) {
    if (status == 429) throw RateLimitError(2);
    if (status == 504) throw TimeoutError();
    if (status >= 400) throw ApiError(status, "failed");
}

std::string describe(int status) {
    try {
        check_status(status);
        return "ok";
    } catch (const RateLimitError& e) {
        return "wait " + std::to_string(e.retry_after()) + " s";
    } catch (const TimeoutError&) {
        return "timeout";
    } catch (const ApiError& e) {
        return std::string("error: ") + e.what();
    }
}

int main() {
    for (int s : {200, 429, 504, 500})
        std::cout << s << ": " << describe(s) << "\n";
}
