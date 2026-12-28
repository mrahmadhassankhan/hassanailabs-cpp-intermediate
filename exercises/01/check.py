# Checks exercise 1. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from _check import Check, same

c = Check(__file__)

M = ('    UsageMeter a, b, idle;\n    a.record(10, 20);\n    a.record(30, 10);\n    a.record(20, 10);\n'
     '    b.record(100, 50);\n')


@c.test("record counts the calls")
def _():
    got = c.values(['a.calls()', 'b.calls()', 'idle.calls()'], setup=M)
    same(got, ['3', '1', '0'], 'calls() after 3, 1 and 0 records')


@c.test("total adds the tokens in and out of every call")
def _():
    got = c.values(['a.total()', 'b.total()', 'idle.total()'], setup=M)
    same(got, ['100', '150', '0'], 'a.total(), b.total(), idle.total()')


@c.test("average is total / calls, and 0 with no calls")
def _():
    got = c.values(['a.average()', 'b.average()', 'idle.average()'], setup=M)
    same(got, ['33.33333333', '150', '0'], 'a.average(), b.average(), idle.average()')


@c.test("busiest returns the address of the larger meter")
def _():
    got = c.values(['(busiest(&a, &b) == &b)', '(busiest(&b, &a) == &b)', '(busiest(&a, &idle) == &a)'], setup=M)
    same(got, ['true', 'true', 'true'], 'busiest(&a, &b), busiest(&b, &a), busiest(&a, &idle)')


@c.test("busiest returns the first meter on a tie, and works with ->")
def _():
    setup = '    UsageMeter x, y;\n    x.record(1, 1);\n    y.record(1, 0);\n    y.record(0, 1);\n'
    got = c.values(['(busiest(&x, &y) == &x)', 'busiest(&x, &y)->calls()'], setup=setup)
    same(got, ['true', '1'], 'busiest(&x, &y) when both totals are 2')


c.done()
