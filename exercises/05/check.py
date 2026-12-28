# Checks exercise 5. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

A = ('    ScoreList a(3);\n    a.at(0) = 0.75f;\n    a.at(1) = 0.5f;\n    a.at(2) = 0.25f;\n')


@c.test("the copy constructor gives the copy its own block")
def _():
    got = c.values(['(b.data() != a.data())', 'b.size()'], setup=A + '    ScoreList b = a;\n')
    same(got, ['true', '3'], 'b has its own block, b.size()')


@c.test("the copy has the same scores")
def _():
    got = c.values(['b.at(0)', 'b.at(1)', 'b.at(2)'], setup=A + '    ScoreList b(a);\n')
    same(got, ['0.75', '0.5', '0.25'], 'b.at(0), b.at(1), b.at(2)')


@c.test("changing the copy leaves the original alone")
def _():
    got = c.values(['a.at(0)', 'b.at(0)'], setup=A + '    ScoreList b = a;\n    b.at(0) = 1;\n')
    same(got, ['0.75', '1'], 'a.at(0) and b.at(0) after b.at(0) = 1')


@c.test("copy assignment copies the size and the scores into its own block")
def _():
    got = c.values(['c.size()', 'c.at(2)', '(c.data() != a.data())'],
                   setup=A + '    ScoreList c(5);\n    c = a;\n')
    same(got, ['3', '0.25', 'true'], 'c.size(), c.at(2), c has its own block')


@c.test("self-assignment a = a keeps the scores")
def _():
    got = c.values(['a.size()', 'a.at(1)'], setup=A + '    ScoreList& same_a = a;\n    a = same_a;\n')
    same(got, ['3', '0.5'], 'a.size(), a.at(1) after a = a')


@c.test("boosted(2) returns a new list and leaves the original alone")
def _():
    got = c.values(['t.at(0)', 't.at(2)', 'a.at(0)'], setup=A + '    ScoreList t = a.boosted(2);\n')
    same(got, ['1.5', '0.5', '0.75'], 't.at(0), t.at(2), a.at(0)')


c.done()
