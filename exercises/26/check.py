# Checks exercise 26. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <string>\n'


def flat(expr):
    return ('[&]{ auto mat = %s; std::string s; for (double x : mat.data()) s += std::to_string(static_cast<int>(x)) + " "; return s; }()' % expr)


@c.test("the list constructor builds a 2x3 matrix, row by row")
def _():
    got = c.values(['m.rows()', 'm.cols()', flat('m')], includes=INC, setup='    Matrix m = {{1, 2, 3}, {4, 5, 6}};\n')
    same(got, ['2', '3', '1 2 3 4 5 6 '], 'Matrix m = {{1, 2, 3}, {4, 5, 6}}')


@c.test("the list constructor throws invalid_argument when rows differ in length")
def _():
    got = c.values(['[&]{ try { Matrix bad = {{1, 2, 3}, {4, 5}}; return std::string("no throw"); } catch (const std::invalid_argument&) { return std::string("threw"); } }()'], includes=INC)
    same(got, ['threw'], 'rows of different length')


@c.test("m(r, c) reads and writes element r * cols + c")
def _():
    got = c.values(['m(1, 2)', 'm(0, 1)', 'm.data()[5]', 'm.data()[1]'], includes=INC,
                   setup='    Matrix m = {{1, 2, 3}, {4, 5, 6}};\n    m(0, 1) = 20;\n    m(1, 2) = 60;\n')
    same(got, ['60', '20', '60', '20'], 'm(r, c)')


@c.test("m(r, c) works on a const matrix and throws out_of_range outside")
def _():
    got = c.values(['cm(1, 0)', '[&]{ try { return m(2, 0); } catch (const std::out_of_range&) { return -1.0; } }()',
                    '[&]{ try { return m(0, 3); } catch (const std::out_of_range&) { return -1.0; } }()'], includes=INC,
                   setup='    Matrix m = {{1, 2, 3}, {4, 5, 6}};\n    const Matrix& cm = m;\n')
    same(got, ['4', '-1', '-1'], 'const access and range check')


@c.test("identity(3) has ones on the diagonal and zeros elsewhere")
def _():
    got = c.values([flat('Matrix::identity(3)'), 'Matrix::identity(1).data().size()'], includes=INC)
    same(got, ['1 0 0 0 1 0 0 0 1 ', '1'], 'identity')


c.done()
