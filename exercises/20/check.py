# Checks exercise 20. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

# apply() inside try: returns the error text, or "applied"
TRY = ('    auto attempt = [](Settings& s, const Updates& u) -> std::string {\n'
       '        try { s.apply(u); return "applied"; }\n'
       '        catch (const std::invalid_argument& e) { return e.what(); }\n'
       '    };\n    Settings s;\n')
SHOW = ['s.get("temperature").value_or(-1)', 's.get("top_p").value_or(-1)', 's.get("max_tokens").value_or(-1)']


@c.test("get gives the value of a known setting")
def _():
    got = c.values(['s.get("temperature").has_value()', 's.get("temperature").value_or(-1)', 's.get("top_p").value_or(-1)'],
                   setup='    Settings s;\n')
    same(got, ['true', '0.7', '0.9'], 'get')


@c.test("get gives an empty std::optional for an unknown setting")
def _():
    got = c.values(['s.get("seed").has_value()', 's.get("").has_value()'], setup='    Settings s;\n')
    same(got, ['false', 'false'], 'get("seed"), get("")')


@c.test("apply sets every update of a good batch")
def _():
    got = c.values(['attempt(s, {{"temperature", 1.2}, {"max_tokens", 512}})'] + SHOW, setup=TRY)
    same(got, ['applied', '1.2', '0.9', '512'], 'good batch')


@c.test("apply throws and changes nothing when one update is bad (strong guarantee)")
def _():
    got = c.values(['(err != "applied")'] + SHOW,
                   setup=TRY + '    std::string err = attempt(s, {{"temperature", 1.5}, {"colour", 1}, {"top_p", 0.5}});\n')
    same(got, ['true', '0.7', '0.9', '256'], 'bad batch')


@c.test("get_or uses value_or: the value, or the fallback")
def _():
    got = c.values(['s.get_or("top_p", 1)', 's.get_or("seed", 42)'], setup='    Settings s;\n')
    same(got, ['0.9', '42'], 'get_or')


c.done()
