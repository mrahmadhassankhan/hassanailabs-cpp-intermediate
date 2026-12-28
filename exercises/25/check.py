# Checks exercise 25. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <future>\n#include <chrono>\n#include <vector>\n#include <string>\n'


@c.test("jobs come out in the order they went in")
def _():
    got = c.values(['q.pop().value_or(-1)', 'q.pop().value_or(-1)', 'q.pop().value_or(-1)'], includes=INC,
                   setup='    JobQueue q;\n    q.push(5);\n    q.push(6);\n    q.push(7);\n')
    same(got, ['5', '6', '7'], 'pop order')


@c.test("pop on a closed, empty queue gives std::nullopt and does not wait")
def _():
    got = c.values(['q.pop().has_value()'], includes=INC, setup='    JobQueue q;\n    q.close();\n')
    same(got, ['false'], 'closed queue')


@c.test("jobs that are already in the queue are still delivered after close")
def _():
    got = c.values(['q.pop().value_or(-1)', 'q.pop().value_or(-1)', 'q.pop().has_value()'], includes=INC,
                   setup='    JobQueue q;\n    q.push(1);\n    q.push(2);\n    q.close();\n')
    same(got, ['1', '2', 'false'], 'after close')


@c.test("a consumer that is already waiting wakes up when a job is pushed")
def _():
    setup = ('    JobQueue q;\n    auto f = std::async(std::launch::async, [&q] { return q.pop().value_or(-1); });\n'
             '    std::this_thread::sleep_for(std::chrono::milliseconds(100));\n    q.push(42);\n')
    got = c.values(['f.get()'], includes=INC, setup=setup)
    same(got, ['42'], 'woken consumer')


@c.test("3 producers and 3 consumers: every job arrives exactly once")
def _():
    setup = ('    JobQueue q;\n    std::vector<long> sums(3, 0), counts(3, 0);\n'
             '    std::vector<std::thread> consumers, producers;\n'
             '    for (int k = 0; k < 3; ++k) consumers.emplace_back([&, k] { while (auto j = q.pop()) { sums[k] += *j; ++counts[k]; } });\n'
             '    for (int k = 0; k < 3; ++k) producers.emplace_back([&q] { for (int i = 1; i <= 1000; ++i) q.push(i); });\n'
             '    for (auto& p : producers) p.join();\n    q.close();\n    for (auto& t : consumers) t.join();\n')
    got = c.values(['sums[0] + sums[1] + sums[2]', 'counts[0] + counts[1] + counts[2]'], includes=INC, setup=setup)
    same(got, ['1501500', '3000'], 'total and count')


c.done()
