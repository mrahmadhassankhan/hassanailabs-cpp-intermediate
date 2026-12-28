# Checks exercise 3. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)


@c.test("add returns the object itself, so calls chain")
def _():
    got = c.values(['(&s.add(5) == &s)', '(&s.add(1).add(2) == &s)'], setup='    TokenStats s(100);\n')
    same(got, ['true', 'true'], 'the address of what add returns, compared with &s')


@c.test("chained adds are all counted by total")
def _():
    got = c.values(['v.total()'], setup='    TokenStats s(100);\n    s.add(10).add(20).add(30);\n'
                                         '    const TokenStats& v = s;\n')
    same(got, ['60'], 's.add(10).add(20).add(30), then total() on a const view')


@c.test("average divides by the number of adds, and is 0 when empty")
def _():
    got = c.values(['a.average()', 'e.average()', 'b.average()'],
                   setup='    TokenStats a(100);\n    a.add(10).add(20).add(30);\n    const TokenStats e(100);\n'
                         '    TokenStats b(100);\n    b.add(7).add(8);\n')
    same(got, ['20', '0', '7.5'], 'average() of 10, 20, 30; of nothing; of 7, 8')


@c.test("over_limit compares the sum with the const limit")
def _():
    got = c.values(['x.over_limit()', 'y.over_limit()', 'z.over_limit()'],
                   setup='    TokenStats x(100);\n    x.add(60);\n    TokenStats y(60);\n    y.add(60);\n'
                         '    TokenStats z(60);\n    z.add(61);\n')
    same(got, ['false', 'false', 'true'], 'over_limit() for 60 of 100, 60 of 60, 61 of 60')


@c.test("total counts its own calls in a mutable member")
def _():
    got = c.values(['r.reads()'], setup='    const TokenStats r(50);\n    r.total();\n    r.total();\n    r.total();\n')
    same(got, ['3'], 'reads() after 3 calls of total()')


c.done()
