# Checks exercise 4. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)


def attempt(code):
    """A lambda that runs code and returns the message of what it throws, or "no exception"."""
    return ('    auto attempt = [&]() -> std::string {\n'
            f'        try {{ {code} }}\n'
            '        catch (const std::exception& e) { return e.what(); }\n'
            '        return "no exception";\n'
            '    };\n')


@c.test("the constructor takes the tokens at once")
def _():
    got = c.values(['b.left()'], setup='    Budget b(100);\n    Reservation r(b, 30);\n')
    same(got, ['70'], 'b.left() after Reservation r(b, 30)')


@c.test("the destructor gives back the unused tokens")
def _():
    got = c.values(['b.left()', 'c.left()'],
                   setup='    Budget b(100), c(100);\n    { Reservation r(b, 30); r.use(12); }\n    { Reservation r(c, 30); }\n')
    same(got, ['88', '100'], 'b.left() after using 12 of 30, c.left() after using 0')


@c.test("the tokens come back even when the model call throws")
def _():
    got = c.values(['b.left()'], setup='    Budget b(100);\n'
                   '    try { Reservation r(b, 30); throw std::runtime_error("model call failed"); }\n'
                   '    catch (const std::exception&) {}\n')
    same(got, ['100'], 'b.left() after a throw inside the reservation\'s block')


@c.test("reserving more than the budget throws, and the budget is unchanged")
def _():
    got = c.values(['attempt()', 'b.left()'], setup='    Budget b(100);\n' + attempt('Reservation r(b, 500);'))
    same(got, ['over budget', '100'], 'Reservation r(b, 500)')


@c.test("use() refuses more tokens than were reserved")
def _():
    got = c.values(['attempt()'], setup='    Budget b(100);\n    Reservation r(b, 10);\n' + attempt('r.use(11);'))
    same(got, ['used more than reserved'], 'r.use(11) on a reservation of 10')


@c.test("a Reservation cannot be copied")
def _():
    got = c.values(['std::is_copy_constructible_v<Reservation>', 'std::is_copy_assignable_v<Reservation>'],
                   includes='#include <type_traits>')
    same(got, ['false', 'false'], 'can copy, can assign')


c.done()
