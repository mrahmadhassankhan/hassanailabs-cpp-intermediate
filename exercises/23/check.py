# Checks exercise 23. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n#include <vector>\n#include <numeric>\n'
RANGE = '    std::vector<int> v(1000);\n    std::iota(v.begin(), v.end(), 1);\n'


def span(n, parts):
    return ('[&]{ std::string s; for (std::size_t i = 0; i < %d; ++i) { auto r = chunk(%d, %d, i); '
            's += std::to_string(r.first) + "-" + std::to_string(r.second) + " "; } return s; }()') % (parts, n, parts)


@c.test("chunk splits 10 items into 3 parts with no gaps")
def _():
    got = c.values([span(10, 3), span(3, 5)], includes=INC)
    same(got, ['0-3 3-6 6-10 ', '0-0 0-1 1-1 1-2 2-3 '], 'chunk')


@c.test("pick_threads never gives more than the hardware, and never less than 1")
def _():
    got = c.values(['pick_threads(8, 4)', 'pick_threads(2, 16)', 'pick_threads(5, 0)', 'pick_threads(0, 4)'], includes=INC)
    same(got, ['4', '2', '1', '1'], 'pick_threads')


@c.test("parallel_sum with 1 thread gives the right sum")
def _():
    got = c.values(['parallel_sum(v, 1)', 'parallel_sum(std::vector<int>{}, 1)'], includes=INC, setup=RANGE)
    same(got, ['500500', '0'], 'sums')


@c.test("parallel_sum gives the same sum with 3, 4 and 7 threads")
def _():
    got = c.values(['parallel_sum(v, 3)', 'parallel_sum(v, 4)', 'parallel_sum(v, 7)'], includes=INC, setup=RANGE)
    same(got, ['500500'] * 3, 'sums')


@c.test("parallel_sum works with more threads than items")
def _():
    got = c.values(['parallel_sum(std::vector<int>{1, 2, 3}, 10)'], includes=INC)
    same(got, ['6'], 'sum of 1, 2, 3')


c.done()
