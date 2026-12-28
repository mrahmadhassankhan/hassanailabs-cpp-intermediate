# Checks exercise 2. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from _check import Check, same

c = Check(__file__)


@c.test("the default constructor gives model tiny and budget 100")
def _():
    got = c.values(['s.get_model()', 's.get_budget()', 's.size()'], setup='    ChatSession s;\n')
    same(got, ['tiny', '100', '0'], 'ChatSession s')


@c.test("the two-parameter constructor sets the model and the budget")
def _():
    got = c.values(['s.get_model()', 's.get_budget()'], setup='    ChatSession s("big", 500);\n')
    same(got, ['big', '500'], 'ChatSession s("big", 500)')


@c.test("a negative budget becomes 0")
def _():
    setup = '    ChatSession neg("small", -5);\n    ChatSession zero("small", 0);\n'
    got = c.values(['neg.get_model()', 'neg.get_budget()', 'zero.get_budget()'], setup=setup)
    same(got, ['small', '0', '0'], '("small", -5) and ("small", 0)')


@c.test("the initializer_list constructor stores the opening messages")
def _():
    setup = ('    ChatSession s{"You are a tutor.", "Hi", "Hello!"};\n'
             '    ChatSession one{"Hi"};\n')
    got = c.values(['s.size()', 's.get_model()', 's.get_budget()', 'one.size()'], setup=setup)
    same(got, ['3', 'tiny', '100', '1'], 's{3 texts} and one{1 text}')


@c.test("the destructor counts every session that dies")
def _():
    setup = ('    {\n        ChatSession a;\n        ChatSession b("big", 5);\n    }\n'
             '    ChatSession* p = new ChatSession{"Hi"};\n    delete p;\n')
    got = c.values(['sessions_closed'], setup=setup)
    same(got, ['3'], '2 left a block, 1 deleted')


c.done()
