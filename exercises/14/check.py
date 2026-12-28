# Checks exercise 14. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

V = '    std::vector<double> z = {1.0, 3.0, 2.0, 0.5};\n'


@c.test("scale divides every score by the temperature")
def _():
    got = c.values(['s.size()', 's[0]', 's[1]', 's[3]'], setup=V + '    auto s = scale(z, 2.0);\n')
    same(got, ['4', '0.5', '1.5', '0.25'], 'scale(z, 2)')


@c.test("total adds doubles without cutting them to ints")
def _():
    got = c.values(['total({0.5, 0.25, 0.125})', 'total({1.5, 2.5})', 'total({})'])
    same(got, ['0.875', '4', '0'], 'total results')


@c.test("argmax gives the position of the largest value")
def _():
    got = c.values(['argmax(z)', 'argmax({0.2, 0.1})', 'argmax({})', 'argmax({-3.0, -1.0, -2.0})'], setup=V)
    same(got, ['1', '0', '-1', '1'], 'argmax results')


@c.test("drop_below really erases the small values")
def _():
    got = c.values(['p.size()', 'p[0]', 'p[1]', 'p[2]'],
                   setup='    std::vector<double> p = {0.4, 0.01, 0.3, 0.02, 0.27};\n    drop_below(p, 0.05);\n')
    same(got, ['3', '0.4', '0.3', '0.27'], 'after drop_below')


@c.test("top_k returns the positions of the k largest, largest first")
def _():
    got = c.values(['t.size()', 't[0]', 't[1]', 't[2]', 'top_k({0.3, 0.7}, 5).size()'],
                   setup='    auto t = top_k({0.1, 0.5, 0.15, 0.25, 0.05, 0.4}, 3);\n')
    same(got, ['3', '1', '5', '3', '2'], 'top_k results')


c.done()
