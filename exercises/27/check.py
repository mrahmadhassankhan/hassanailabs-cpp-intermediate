# Checks exercise 27. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n'
SET = '    Matrix a = {{1, 2, 3}, {4, 5, 6}};\n    Matrix b = {{7, 8}, {9, 10}, {11, 12}};\n'


def flat(expr):
    return ('[&]{ auto mat = %s; std::string s = std::to_string(mat.rows()) + "x" + std::to_string(mat.cols()) + ":"; '
            'for (double x : mat.data()) s += " " + std::to_string(static_cast<int>(x)); return s; }()' % expr)


def threw(expr):
    return '[&]{ try { auto m = %s; (void)m; return std::string("no throw"); } catch (const std::invalid_argument&) { return std::string("threw"); } }()' % expr


@c.test("a * b gives the 2x2 product [[58, 64], [139, 154]]")
def _():
    same(c.values([flat('a * b')], includes=INC, setup=SET), ['2x2: 58 64 139 154'], 'a * b')


@c.test("the product works for a row times a column, and with the identity")
def _():
    got = c.values([flat('Matrix{{1, 2, 3}} * Matrix{{4}, {5}, {6}}'), flat('a * Matrix{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}')], includes=INC, setup=SET)
    same(got, ['1x1: 32', '2x3: 1 2 3 4 5 6'], 'row times column, identity')


@c.test("a * a throws invalid_argument (3 columns is not 2 rows)")
def _():
    same(c.values([threw('a * a')], includes=INC, setup=SET), ['threw'], 'a * a')


@c.test("transpose turns a 2x3 matrix into a 3x2 matrix")
def _():
    got = c.values([flat('transpose(a)'), flat('transpose(transpose(a))')], includes=INC, setup=SET)
    same(got, ['3x2: 1 4 2 5 3 6', '2x3: 1 2 3 4 5 6'], 'transpose')


@c.test("add_row adds the bias to every row, and rejects a wrong bias")
def _():
    got = c.values([flat('add_row(a, Matrix{{10, 20, 30}})'), threw('add_row(a, Matrix{{1, 2}})')], includes=INC, setup=SET)
    same(got, ['2x3: 11 22 33 14 25 36', 'threw'], 'add_row')


c.done()
