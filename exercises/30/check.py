# Checks exercise 30. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n#include <format>\n'


def f(expr, digits=4):
    return 'std::format("{:.%df}", %s)' % (digits, expr)


@c.test("mse of {0.9, 0.2} against {1, 0} is 0.025, and of a perfect guess is 0")
def _():
    got = c.values([f('mse({0.9, 0.2}, {1.0, 0.0})'), f('mse({1.0, 0.0}, {1.0, 0.0})'), f('mse({0.0, 1.0}, {1.0, 0.0})')], includes=INC)
    same(got, ['0.0250', '0.0000', '1.0000'], 'mse')


@c.test("slope(w, x, y) is 2 * (w * x - y) * x, for example slope(0, 2, 6) is -24")
def _():
    got = c.values([f('slope(0.0, 2.0, 6.0)', 2), f('slope(3.0, 2.0, 6.0)', 2), f('slope(1.0, 3.0, 4.0)', 2)], includes=INC)
    same(got, ['-24.00', '0.00', '-6.00'], 'slope')


@c.test("descend moves against the slope: descend(1, -24, 0.05) is 2.2")
def _():
    got = c.values([f('descend(1.0, -24.0, 0.05)', 2), f('descend(5.0, 4.0, 0.5)', 2)], includes=INC)
    same(got, ['2.20', '3.00'], 'descend')


@c.test("fit(2, 6, 0.05, 50) finds the weight 3, and 1 step gives 1.2")
def _():
    got = c.values([f('fit(2.0, 6.0, 0.05, 50)', 3), f('fit(2.0, 6.0, 0.05, 1)', 2), f('fit(2.0, 6.0, 0.05, 0)', 2)], includes=INC)
    same(got, ['3.000', '1.20', '0.00'], 'fit')


@c.test("fit works for another example: fit(4, 2, 0.02, 100) finds 0.5")
def _():
    same(c.values([f('fit(4.0, 2.0, 0.02, 100)', 3)], includes=INC), ['0.500'], 'fit(4, 2, 0.02, 100)')


c.done()
