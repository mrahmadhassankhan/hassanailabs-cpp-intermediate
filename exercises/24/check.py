# Checks exercise 24. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import re
from _check import Check, same, has

c = Check(__file__)
INC = '#include <vector>\n#include <thread>\n#include <string>\n'

HAMMER = ('template <typename C>\nlong hammer(C& counter) {\n    std::vector<std::thread> pool;\n'
          '    for (int t = 0; t < 8; ++t) pool.emplace_back([&counter] { for (int i = 0; i < 200000; ++i) counter.add(1); });\n'
          '    for (std::thread& th : pool) th.join();\n    return counter.total();\n}\n')


@c.test("SafeCounter does not lose counts with 8 threads")
def _():
    got = c.values(['hammer(counter)'], includes=INC + HAMMER, setup='    SafeCounter counter;\n')
    same(got, ['1600000'], 'SafeCounter total')


@c.test("AtomicCounter does not lose counts with 8 threads")
def _():
    got = c.values(['hammer(counter)'], includes=INC + HAMMER, setup='    AtomicCounter counter;\n')
    same(got, ['1600000'], 'AtomicCounter total')


@c.test("AtomicCounter is really a std::atomic")
def _():
    if 'std::atomic<long>' not in re.sub(r'//.*', '', c.source()):
        raise AssertionError('AtomicCounter should keep its total in a std::atomic<long> (TODO 2)')


@c.test("SafeCounter really uses a lock")
def _():
    src = re.sub(r'//.*', '', c.source())
    if 'lock(m_)' not in src:
        raise AssertionError('SafeCounter::add should lock m_ with a std::lock_guard (TODO 1)')


@c.test("transfer keeps the totals right when two threads move money both ways")
def _():
    setup = ('    Account a, b;\n    a.balance = 1000000;\n    b.balance = 1000000;\n'
             '    std::vector<std::thread> pool;\n'
             '    for (int k = 0; k < 2; ++k) pool.emplace_back([&] { for (int i = 0; i < 200000; ++i) transfer(a, b, 1); });\n'
             '    for (int k = 0; k < 2; ++k) pool.emplace_back([&] { for (int i = 0; i < 200000; ++i) transfer(b, a, 2); });\n'
             '    for (std::thread& t : pool) t.join();\n')
    got = c.values(['a.balance', 'b.balance'], includes=INC, setup=setup)
    same(got, ['1400000', '600000'], 'balances')


c.done()
