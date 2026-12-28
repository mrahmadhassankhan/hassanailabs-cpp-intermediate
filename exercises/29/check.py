# Checks exercise 29. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n#include <format>\n'


def f4(expr):
    return 'std::format("{:.4f}", %s)' % expr


@c.test("relu keeps positive numbers and turns negative ones into 0")
def _():
    same(c.values([f4('relu(-2.0)'), f4('relu(3.5)'), f4('relu(0.0)')], includes=INC), ['0.0000', '3.5000', '0.0000'], 'relu(-2), relu(3.5), relu(0)')


@c.test("sigmoid(0) is 0.5, sigmoid(2) is about 0.8808, sigmoid(-2) is about 0.1192")
def _():
    same(c.values([f4('sigmoid(0.0)'), f4('sigmoid(2.0)'), f4('sigmoid(-2.0)')], includes=INC), ['0.5000', '0.8808', '0.1192'], 'sigmoid values')


def vec(expr):
    return ('[&]{ auto v = %s; std::string s; for (double x : v) s += std::format("{:.2f} ", x); return s; }()' % expr)


@c.test("layer_forward computes bias plus the weighted sums")
def _():
    got = c.values([vec('layer_forward({1, 2, 3}, {{0.5, -1}, {0.25, 0.5}, {-0.5, 1}}, {0.1, -0.1})'), vec('layer_forward({0, 0}, {{9, 9}, {9, 9}}, {1, 2})')], includes=INC)
    same(got, ['-0.40 2.90 ', '1.00 2.00 '], 'layer_forward')


@c.test("random_weights gives n numbers in [-1, 1], the same for the same seed")
def _():
    expr = ('[&]{ auto a = random_weights(50, 42); auto b = random_weights(50, 42); auto d = random_weights(50, 7); bool in = true; '
            'for (double x : a) if (x < -1.0 || x > 1.0) in = false; return std::to_string(a.size()) + " " + (in ? "range-ok" : "range-bad") + " " + (a == b ? "same" : "diff") + " " + (a == d ? "same" : "diff"); }()')
    same(c.values([expr], includes=INC), ['50 range-ok same diff'], 'random_weights')


@c.test("the weights are not all equal and not all zero")
def _():
    expr = '[&]{ auto a = random_weights(20, 1); int zeros = 0; for (double x : a) if (x == 0.0) ++zeros; return std::string(zeros < 3 && a[0] != a[1] ? "varied" : "flat"); }()'
    same(c.values([expr], includes=INC), ['varied'], 'random_weights variety')


c.done()
