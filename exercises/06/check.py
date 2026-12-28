# Checks exercise 6. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)


@c.test("u += other adds the prompt and reply tokens")
def _():
    got = c.values(['u.prompt()', 'u.reply()'], setup='    Usage u(10, 20);\n    u += Usage(1, 2);\n')
    same(got, ['11', '22'], 'Usage(10, 20) += Usage(1, 2)')


@c.test("a + b makes a new Usage and leaves a and b alone")
def _():
    got = c.values(['s.prompt()', 's.reply()', 'a.total()'],
                   setup='    Usage a(10, 20), b(5, 1);\n    Usage s = a + b;\n')
    same(got, ['15', '21', '30'], 's.prompt(), s.reply(), a.total()')


@c.test("u * 3 and 3 * u give the usage of three requests")
def _():
    got = c.values(['(u * 3).prompt()', '(3 * u).total()', 'u.total()'], setup='    Usage u(100, 40);\n')
    same(got, ['300', '420', '140'], 'u*3 prompt, 3*u total, u total')


@c.test("<, > and == compare the total number of tokens")
def _():
    got = c.values(['(Usage(4, 6) < Usage(10, 11))', '(Usage(10, 11) > Usage(4, 6))', '(Usage(4, 6) == Usage(7, 3))'])
    same(got, ['true', 'true', 'true'], '10 < 21, 21 > 10, 10 == 10')


@c.test("std::sort puts the cheapest request first")
def _():
    setup = ('    std::vector<Usage> v = {Usage(300, 200), Usage(10, 5), Usage(100, 80)};\n'
             '    std::sort(v.begin(), v.end());\n')
    got = c.values(['v[0].total()', 'v[1].total()', 'v[2].total()'], setup=setup)
    same(got, ['15', '180', '500'], 'totals after sorting')


c.done()
