# Checks exercise 10. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

INT = ['w.size()', '(w.size() ? w.oldest() : -1)', '(w.size() ? w.newest() : -1)', 'w.dropped()']
STR = ['(w.size() ? w.oldest() : std::string("(empty)"))', '(w.size() ? w.newest() : std::string("(empty)"))', 'w.dropped()']


@c.test("push keeps every item while there is room")
def _():
    got = c.values(INT, setup='    Window<int> w(3);\n    w.push(1);\n    w.push(2);\n')
    same(got, ['2', '1', '2', '0'], 'push 1, 2 into Window(3)')


@c.test("push drops the oldest item when the window is full")
def _():
    got = c.values(INT, setup='    Window<int> w(3);\n    for (int i = 1; i <= 5; i++) w.push(i);\n')
    same(got, ['3', '3', '5', '2'], 'push 1 to 5 into Window(3)')


@c.test("Window<std::string> keeps the newest messages")
def _():
    got = c.values(STR, setup='    Window<std::string> w(2);\n    w.push("hi");\n    w.push("how are you?");\n    w.push("fine");\n')
    same(got, ['how are you?', 'fine', '1'], '3 messages into Window(2)')


@c.test("contains finds only the items still in the window")
def _():
    got = c.values(['w.contains(4)', 'w.contains(5)', 'w.contains(1)'],
                   setup='    Window<int> w(3);\n    for (int i = 1; i <= 5; i++) w.push(i);\n')
    same(got, ['true', 'true', 'false'], 'contains(4), contains(5), contains(1)')


@c.test("Window<> uses int by default")
def _():
    got = c.values(['w.size()', 'w.contains(7)'], setup='    Window<> w(2);\n    w.push(7);\n')
    same(got, ['1', 'true'], 'Window<> w(2) after push(7): size(), contains(7)')


c.done()
