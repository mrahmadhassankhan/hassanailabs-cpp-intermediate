# Checks exercise 16. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

A = '    TokenBuffer a(3);\n    a.at(0) = 101;\n    a.at(1) = 7592;\n    a.at(2) = 102;\n'


def token_buffer_class():
    m = re.search(r'class\s+TokenBuffer\s*\{(.*?)\n\};', c.source(), re.S)
    if not m:
        raise AssertionError('class TokenBuffer was not found')
    return re.sub(r'//[^\n]*', '', m.group(1))      # the class body, without comments


@c.test("a copy of TokenBuffer is deep: changing the copy leaves the original alone")
def _():
    got = c.values(['a.at(1)', 'b.at(1)', 'b.size()'], setup=A + '    TokenBuffer b = a;\n    b.at(1) = 2088;\n')
    same(got, ['7592', '2088', '3'], 'a.at(1), b.at(1), b.size() after b.at(1) = 2088')


@c.test("copy assignment gives TokenBuffer its own copy of every id")
def _():
    got = c.values(['c.size()', 'c.at(2)', 'a.at(0)'], setup=A + '    TokenBuffer c(5);\n    c = a;\n    c.at(0) = 1;\n')
    same(got, ['3', '102', '101'], 'c.size(), c.at(2), a.at(0)')


@c.test("TokenBuffer follows the rule of zero: no destructor, no new or delete")
def _():
    body = token_buffer_class()
    found = [w for w in ('~TokenBuffer', 'new ', 'delete', 'operator=') if w in body]
    same(found, [], 'left in TokenBuffer')


@c.test("ModelHandle is non-copyable: both copy functions are deleted")
def _():
    got = c.values(['std::is_copy_constructible_v<ModelHandle>', 'std::is_copy_assignable_v<ModelHandle>'],
                   includes='#include <type_traits>')
    same(got, ['false', 'false'], 'can copy-construct, can copy-assign')


@c.test("a ModelHandle used by reference is loaded once and unloaded once")
def _():
    setup = ('    int during = 0;\n    {\n        ModelHandle m("tiny-chat");\n        const ModelHandle& r = m;\n'
             '        during = loaded;\n        (void)r;\n    }\n')
    got = c.values(['during', 'loaded'], setup=setup)
    same(got, ['1', '0'], 'models loaded inside the block, and after it')


c.done()
