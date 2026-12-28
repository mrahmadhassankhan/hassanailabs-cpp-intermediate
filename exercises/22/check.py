# Checks exercise 22. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)
INC = '#include <sstream>\n#include <vector>\n#include <string>\n'
FILE = '    std::stringstream file(std::ios::in | std::ios::out | std::ios::binary);\n'
GOOD = FILE + '    write_ints(file, {7, 8, 9});\n'


@c.test("write_ints writes 4 bytes for the count and 4 bytes per number")
def _():
    got = c.values(['file.str().size()',
                    '(file.str().size() > 4 ? static_cast<int>(static_cast<unsigned char>(file.str()[0])) : -1)',
                    '(file.str().size() > 4 ? static_cast<int>(static_cast<unsigned char>(file.str()[4])) : -1)'], includes=INC, setup=GOOD)
    same(got, ['16', '3', '7'], 'write_ints')


@c.test("read_ints brings the same numbers back")
def _():
    got = c.values(['ok', 'back.size()', '(back.size() == 3 ? back[0] + back[1] + back[2] : -1)'], includes=INC,
                   setup=GOOD + '    std::vector<std::int32_t> back;\n    bool ok = read_ints(file, back);\n')
    same(got, ['true', '3', '24'], 'read_ints')


@c.test("read_ints returns false when the stream is too short")
def _():
    got = c.values(['okgood', 'ok', 'back.size()'], includes=INC,
                   setup=GOOD + '    std::vector<std::int32_t> whole;\n    bool okgood = read_ints(file, whole);\n    std::string cut = std::string("\\3\\0\\0\\0\\7\\0\\0\\0", 8);\n    std::stringstream shortf(cut, std::ios::in | std::ios::out | std::ios::binary);\n'
                   '    std::vector<std::int32_t> back;\n    bool ok = read_ints(shortf, back);\n')
    same(got, ['true', 'false', '0'], 'good stream, then a short one')


@c.test("get_at jumps to one number with seekg")
def _():
    got = c.values(['get_at(file, 0)', 'get_at(file, 2)', 'get_at(file, 1)'], includes=INC, setup=GOOD)
    same(got, ['7', '9', '8'], 'get_at')


@c.test("get_at throws std::out_of_range past the end")
def _():
    got = c.values(['[&]{ try { get_at(file, 3); return std::string("no throw"); } catch (const std::out_of_range&) { return std::string("threw"); } }()'],
                   includes=INC, setup=GOOD)
    same(got, ['threw'], 'get_at(file, 3)')


c.done()
