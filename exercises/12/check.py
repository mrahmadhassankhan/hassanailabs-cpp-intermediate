# Checks exercise 12. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

S = '    TokenCounter tc;\n    tc.add_text("the cat sat on the mat");\n    tc.add_text("the dog sat");'


@c.test("count gives how many times a word was seen, and 0 for a new word")
def _():
    got = c.values(['tc.count("the")', 'tc.count("sat")', 'tc.count("mat")', 'tc.count("bird")'], setup=S)
    same(' '.join(got), '3 2 1 0', 'count of the, sat, mat, bird')


@c.test("distinct counts the different words")
def _():
    got = c.values(['tc.distinct()', 'empty.distinct()'], setup=S + '\n    TokenCounter empty;')
    same(' '.join(got), '6 0', 'distinct(), and for an empty counter')


@c.test("top(k) lists the most frequent words with their counts")
def _():
    got = c.values(['tc.top(1)', 'tc.top(2)'], setup=S)
    same(' | '.join(got), 'the:3 | the:3 sat:2', 'top(1) | top(2)')


@c.test("equal counts come in alphabetical order")
def _():
    got = c.values(['tc.top(4)'], setup=S)
    same(' | '.join(got), 'the:3 sat:2 cat:1 dog:1', 'top(4)')


@c.test("top(k) with k bigger than the vocabulary lists every word; top(0) is empty")
def _():
    got = c.values(['tc.top(10)', '"[" + tc.top(0) + "]"'], setup=S)
    same(' | '.join(got), 'the:3 sat:2 cat:1 dog:1 mat:1 on:1 | []', 'top(10) | top(0)')


c.done()
