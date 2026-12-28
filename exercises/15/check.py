# Checks exercise 15. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

MOVED = ('    ModelWeights a("tiny", 4);\n    a.fill(0.5f);\n    const float* p = a.raw();\n'
         '    ModelWeights b(std::move(a));\n')


@c.test("the move constructor takes the block (same address, no copy)")
def _():
    got = c.values(['b.size()', 'b.at(0)', '(b.raw() == p)', 'copies'], setup=MOVED)
    same(got, ['4', '0.5', 'true', '0'], 'size, at(0), same block, copies')


@c.test("the moved-from object is left empty")
def _():
    got = c.values(['a.size()', '(a.raw() == nullptr)'], setup=MOVED)
    same(got, ['0', 'true'], 'a.size(), a.raw() == nullptr')


@c.test("move assignment releases the old block and takes the new one")
def _():
    setup = ('    ModelWeights a("tiny", 4);\n    const float* p = a.raw();\n'
             '    ModelWeights c("old", 2);\n    c = std::move(a);\n')
    got = c.values(['c.size()', '(c.raw() == p)', 'live_blocks'], setup=setup)
    same(got, ['4', 'true', '1'], 'c.size(), c.raw() == p, live_blocks')


@c.test("both move functions are noexcept")
def _():
    got = c.values(['std::is_nothrow_move_constructible_v<ModelWeights>',
                    'std::is_nothrow_move_assignable_v<ModelWeights>'], includes='#include <type_traits>')
    same(got, ['true', 'true'], 'nothrow move constructor, assignment')


@c.test("a growing vector of models moves them and never copies")
def _():
    setup = ('    std::vector<ModelWeights> zoo;\n'
             '    for (int i = 0; i < 5; i++) zoo.push_back(ModelWeights("m" + std::to_string(i), 3));\n')
    got = c.values(['zoo.size()', 'copies', 'live_blocks'], setup=setup)
    same(got, ['5', '0', '5'], 'zoo.size(), copies, live_blocks')


c.done()
