# Checks exercise 11. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

CAN_MEAN = 'template <typename T>\nconstexpr bool can_mean = requires(const std::vector<T>& v) { mean(v); };\n'


@c.test("Numeric accepts int, long, float and double")
def _():
    got = c.values(['Numeric<int>', 'Numeric<long>', 'Numeric<float>', 'Numeric<double>'])
    same(' '.join(got), 'true true true true', 'int long float double')


@c.test("Numeric rejects bool and std::string")
def _():
    got = c.values(['Numeric<bool>', 'Numeric<std::string>'])
    same(' '.join(got), 'false false', 'bool std::string')


@c.test("mean averages int and double scores, and gives 0 for no scores")
def _():
    got = c.values(['mean(std::vector<int>{3, 5, 4})', 'mean(std::vector<double>{0.5, 1.0})',
                    'mean(std::vector<int>{})'])
    same(' '.join(got), '4 0.75 0', 'mean of {3, 5, 4}, {0.5, 1.0} and {}')


@c.test("mean is constrained: a vector of strings or bools is rejected")
def _():
    got = c.values(['can_mean<int>', 'can_mean<float>', 'can_mean<std::string>', 'can_mean<bool>'], includes=CAN_MEAN)
    same(' '.join(got), 'true true false false', 'int float string bool')


@c.test("HasSize is true for std::string and std::vector, false for int")
def _():
    got = c.values(['HasSize<std::string>', 'HasSize<std::vector<int>>', 'HasSize<int>'])
    same(' '.join(got), 'true true false', 'string vector int')


@c.test("total_size adds up the lengths of the messages")
def _():
    got = c.values(['total_size(std::vector<std::string>{"hi", "how are you?"})'])
    same(' '.join(got), '14', 'total_size of {"hi", "how are you?"}')


c.done()
