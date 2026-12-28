# Checks exercise 17. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

TWO = ('    Router r;\n'
       '    r.add(std::make_unique<EchoModel>());\n'
       '    r.add(std::make_unique<UpperModel>());\n')


@c.test("add takes ownership: count() and Model::alive")
def _():
    got = c.values(['r.count()', 'Model::alive'], setup=TWO)
    same(got, ['2', '2'], 'count(), alive after 2 adds')


@c.test("ask finds a model by its name")
def _():
    got = c.values(['r.ask("upper", "hi")', 'r.ask("echo", "ok")'], setup=TWO)
    same(got, ['HI', 'ok'], 'the two replies')


@c.test("take moves a model out to the caller")
def _():
    got = c.values(['(m ? m->name() : std::string("nullptr"))', 'r.count()', 'Model::alive'],
                   setup=TWO + '    std::unique_ptr<Model> m = r.take("echo");\n')
    same(got, ['echo', '1', '2'], 'm->name(), count(), alive')


@c.test("an unknown name: take gives nullptr, ask says so")
def _():
    got = c.values(['(r.take("big") == nullptr)', '(r.ask("big", "hi") == "no model called big")', 'r.count()'],
                   setup=TWO)
    same(got, ['true', 'true', '2'], 'take, ask, count()')


@c.test("no leaks: every model is freed with the router")
def _():
    got = c.values(['inside', 'Model::alive'],
                   setup='    int inside = -1;\n    {\n' + TWO.replace('    ', '        ') + '        inside = Model::alive;\n    }\n')
    same(got, ['2', '0'], 'alive inside, alive after')


c.done()
