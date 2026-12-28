# Checks exercise 9. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from _check import Check, same

c = Check(__file__)


@c.test("argmax finds the position of the largest score")
def _():
    got = c.values(['argmax(std::vector<float>{0.1f, 0.7f, 0.2f})', 'argmax(std::vector<int>{3, 9, 9})',
                    'argmax(std::vector<double>{-2.5, -1.5})', 'argmax(std::vector<double>{})'])
    same(got, ['1', '1', '1', '-1'], 'argmax of {0.1, 0.7, 0.2}, {3, 9, 9}, {-2.5, -1.5} and {}')


@c.test("argmax works for any type, and with an explicit template argument")
def _():
    got = c.values(['argmax(std::vector<std::string>{"apple", "pear", "fig"})', 'argmax<double>({1.5, 2.5, 0.5})'])
    same(got, ['1', '1'], 'argmax of {"apple", "pear", "fig"} and argmax<double>({1.5, 2.5, 0.5})')


@c.test("weighted_sum with values and weights of the same type")
def _():
    got = c.values(['weighted_sum(std::vector<double>{1, 2, 3}, std::vector<double>{0.5, 0.25, 0.25})',
                    'weighted_sum(std::vector<double>{4, 5}, std::vector<double>{0.5})'])
    same(got, ['1.75', '2'], 'weighted_sum({1, 2, 3}, {0.5, 0.25, 0.25}) and ({4, 5}, {0.5})')


@c.test("weighted_sum mixes two types: int values, double weights (typename U)")
def _():
    got = c.values(['weighted_sum(std::vector<int>{1, 2, 3}, std::vector<double>{0.5, 0.25, 0.25})',
                    'weighted_sum(std::vector<float>{2.0f}, std::vector<int>{3})'])
    same(got, ['1.75', '6'], 'weighted_sum(int {1, 2, 3}, double {0.5, 0.25, 0.25}) and (float {2}, int {3})')


@c.test("fits<Budget> compares the total with a non-type template parameter")
def _():
    got = c.values(['fits<10>(std::vector<int>{3, 4, 3})', 'fits<9>(std::vector<int>{3, 4, 3})',
                    'fits<0>(std::vector<int>{})'])
    same(got, ['true', 'false', 'true'], 'fits<10>({3, 4, 3}), fits<9>({3, 4, 3}) and fits<0>({})')


c.done()
