# Checks exercise 28. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n#include <thread>\n'


def vec(expr):
    return ('[&]{ auto v = %s; std::string s; for (double x : v) s += std::to_string(static_cast<int>(x)) + " "; return s; }()' % expr)


@c.test("multiply_ikj gives [[58, 64], [139, 154]] for 2x3 times 3x2")
def _():
    got = c.values([vec('multiply_ikj({1, 2, 3, 4, 5, 6}, {7, 8, 9, 10, 11, 12}, 2, 3, 2)')], includes=INC)
    same(got, ['58 64 139 154 '], 'multiply_ikj')


@c.test("multiply_ikj works for a 1x3 times 3x1 and starts from zero each time")
def _():
    got = c.values([vec('multiply_ikj({1, 2, 3}, {4, 5, 6}, 1, 3, 1)'), vec('multiply_ikj({2, 0, 0, 2}, {1, 2, 3, 4}, 2, 2, 2)')], includes=INC)
    same(got, ['32 ', '2 4 6 8 '], 'small products')


@c.test("row_range splits 10 rows between 4 threads with nothing lost")
def _():
    expr = '[&]{ std::string s; for (unsigned p = 0; p < 4; ++p) { auto r = row_range(10, 4, p); s += std::to_string(r.first) + "-" + std::to_string(r.second) + " "; } return s; }()'
    same(c.values([expr], includes=INC), ['0-2 2-5 5-7 7-10 '], 'row_range(10, 4, p)')


@c.test("row_range with 1 part covers everything")
def _():
    expr = '[&]{ auto r = row_range(7, 1, 0); return std::to_string(r.first) + "-" + std::to_string(r.second); }()'
    same(c.values([expr], includes=INC), ['0-7'], 'row_range(7, 1, 0)')


@c.test("elapsed_ms measures a 60 ms sleep and runs the function once")
def _():
    expr = '[&]{ int calls = 0; long long t = elapsed_ms([&] { ++calls; std::this_thread::sleep_for(std::chrono::milliseconds(60)); }); return std::to_string(calls) + " " + (t >= 55 && t < 400 ? "ok" : "bad " + std::to_string(t)); }()'
    same(c.values([expr], includes=INC), ['1 ok'], 'elapsed_ms')


c.done()
