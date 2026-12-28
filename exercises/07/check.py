# Checks exercise 7. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

S = '    EchoModel e;\n    WordCountModel w;\n    Model* pe = &e;\n    Model* pw = &w;\n'


@c.test("EchoModel answers through a Model pointer (virtual reply)")
def _():
    got = c.values(['pe->reply("hi")', 'pe->reply("what is C++?")'], setup=S)
    same(got, ['You said: hi', 'You said: what is C++?'], 'pe->reply("hi") and pe->reply("what is C++?")')


@c.test("WordCountModel counts the words of the prompt")
def _():
    got = c.values(['pw->reply("one two three")', 'pw->reply("")', 'pw->reply("  spaced   out  ")'], setup=S)
    same(got, ['3 words', '0 words', '2 words'], 'reply to "one two three", "" and "  spaced   out  "')


@c.test("name() is virtual too")
def _():
    got = c.values(['pe->name()', 'pw->name()'], setup=S)
    same(got, ['echo', 'words'], 'name() through a Model pointer')


@c.test("ask_all asks every model the same prompt")
def _():
    got = c.values(['ask_all({pe, pw}, "hi there")', 'ask_all({pw}, "a b c d")', '"[" + ask_all({}, "x") + "]"'],
                   setup=S)
    same(got, ['echo: You said: hi there | words: 2 words', 'words: 4 words', '[]'],
         'ask_all({echo, words}, "hi there"), ask_all({words}, "a b c d"), ask_all({}, "x")')


@c.test("delete through a Model* runs ~WordCountModel (virtual destructor)")
def _():
    got = c.values(['WordCountModel::destroyed - before'],
                   setup='    int before = WordCountModel::destroyed;\n    Model* d = new WordCountModel();\n    delete d;\n')
    same(got, ['1'], 'destructor runs after delete through a Model*')


c.done()
