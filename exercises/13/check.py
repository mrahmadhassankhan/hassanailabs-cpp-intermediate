# Checks exercise 13. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

R = ('    std::vector<Reply> r = {{"Sure!", 0.4}, {"Your refund is on its way.", 0.9},\n'
     '                            {"Please send the order number.", 0.7}, {"Refunds take 5 days.", 0.9}};\n')
# 30 replies r0 ... r29 with only three different scores: a check that only stable_sort passes
MANY = ('    std::vector<Reply> r;\n'
        '    for (int i = 0; i < 30; i++) r.push_back({"r" + std::to_string(i), double(i % 3)});\n'
        '    rank(r);\n    std::string order;\n    for (const Reply& x : r) order += x.text + " ";\n')


@c.test("count_long counts the replies with at least n characters")
def _():
    got = c.values(['count_long(r, 20)', 'count_long(r, 27)', 'count_long(r, 100)'], setup=R)
    same(got, ['3', '1', '0'], 'count_long with n = 20, 27, 100')


@c.test("rank puts the highest score first")
def _():
    got = c.values(['r[0].score', 'r[2].score', 'r[3].score'], setup=R + '    rank(r);\n')
    same(got, ['0.9', '0.7', '0.4'], 'scores at 0, 2 and 3 after rank')


@c.test("rank keeps equal scores in their first order (stable_sort)")
def _():
    got = c.values(['order.substr(0, 20)'], setup=MANY)
    same(got, ['r2 r5 r8 r11 r14 r17'], 'scores 0, 1, 2, 0, 1, 2 ...: the first six')


@c.test("first_with returns the first reply that contains the word, or (none)")
def _():
    got = c.values(['first_with(s, "fund")', 'first_with(s, "order")', 'first_with(s, "pizza")'],
                   setup='    std::vector<Reply> s = {{"hi", 0.1}, {"refund sent", 0.9}, {"order 42?", 0.5}};\n')
    same(got, ['refund sent', 'order 42?', '(none)'], 'first_with "fund", "order", "pizza"')


@c.test("make_filter returns a std::function that keeps its own copy of min")
def _():
    got = c.values(['f(Reply{"a", 0.8})', 'f(Reply{"b", 0.79})', 'std::count_if(r.begin(), r.end(), make_filter(0.5))'],
                   setup=R + '    std::function<bool(const Reply&)> f;\n    { double m = 0.8; f = make_filter(m); m = 0; }\n')
    same(got, ['true', 'false', '3'], 'make_filter results')


c.done()
