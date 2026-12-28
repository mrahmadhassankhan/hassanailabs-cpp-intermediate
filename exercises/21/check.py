# Checks exercise 21. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <sstream>\n#include <vector>\n'
READ = ('    int skipped = -1;\n    std::istringstream in("user|a\\nbad line\\n\\nassistant|b|c\\n");\n'
        '    auto v = read_all(in, skipped);\n')


@c.test("operator<< writes a message as role|text")
def _():
    got = c.values(['[&]{ std::ostringstream o; o << Message{"user", "hi there"}; return o.str(); }()',
                    '[&]{ std::ostringstream o; o << Message{"assistant", ""}; return o.str(); }()'], includes=INC)
    same(got, ['user|hi there', 'assistant|'], 'operator<<')


@c.test("operator>> splits a line at the first |")
def _():
    got = c.values(['[&]{ std::istringstream i("assistant|a|b"); Message m; i >> m; return m.role + "/" + m.text; }()'], includes=INC)
    same(got, ['assistant/a|b'], 'operator>>')


@c.test("operator>> sets failbit for a line with no | or no role")
def _():
    got = c.values(['[&]{ std::istringstream i("no bar here"); Message m; return bool(i >> m); }()',
                    '[&]{ std::istringstream i("|text"); Message m; return bool(i >> m); }()',
                    '[&]{ std::istringstream i("user|ok"); Message m; return bool(i >> m); }()'], includes=INC)
    same(got, ['false', 'false', 'true'], 'bad lines')


@c.test("read_all keeps the good messages")
def _():
    got = c.values(['v.size()', '(v.size() > 0 ? v[0].role + ":" + v[0].text : std::string("none"))',
                    '(v.size() > 1 ? v[1].role + ":" + v[1].text : std::string("none"))'], includes=INC, setup=READ)
    same(got, ['2', 'user:a', 'assistant:b|c'], 'read_all messages')


@c.test("read_all counts the skipped lines")
def _():
    got = c.values(['skipped'], includes=INC, setup=READ)
    same(got, ['2'], 'skipped')


c.done()
