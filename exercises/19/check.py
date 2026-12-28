# Checks exercise 19. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

KIND = ('    auto kind = [](int s) -> std::string {\n'
        '        try { check_status(s); }\n'
        '        catch (const RateLimitError&) { return "Rate"; }\n'
        '        catch (const TimeoutError&) { return "Timeout"; }\n'
        '        catch (const ApiError& e) { return "Api " + std::to_string(e.status()); }\n'
        '        return "none";\n'
        '    };\n')


@c.test("RateLimitError is an ApiError with status 429")
def _():
    got = c.values(['std::string(RateLimitError(5).what())', 'RateLimitError(5).status()', 'RateLimitError(5).retry_after()'])
    same(got, ['HTTP 429: rate limited', '429', '5'], 'RateLimitError(5)')


@c.test("TimeoutError is an ApiError with status 504")
def _():
    got = c.values(['std::string(TimeoutError().what())', 'TimeoutError().status()'])
    same(got, ['HTTP 504: timeout', '504'], 'TimeoutError()')


@c.test("check_status throws the right type")
def _():
    got = c.values(['kind(200)', 'kind(429)', 'kind(504)', 'kind(404)'], setup=KIND)
    same(got, ['none', 'Rate', 'Timeout', 'Api 404'], 'check_status')


@c.test("describe catches RateLimitError and TimeoutError by type")
def _():
    got = c.values(['describe(200)', 'describe(429)', 'describe(504)'])
    same(got, ['ok', 'wait 2 s', 'timeout'], 'describe')


@c.test("describe gives the message of any other ApiError")
def _():
    got = c.values(['describe(500)', 'describe(404)'])
    same(got, ['error: HTTP 500: failed', 'error: HTTP 404: failed'], 'describe')


c.done()
