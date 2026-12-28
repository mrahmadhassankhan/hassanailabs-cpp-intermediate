# Checks exercise 8. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

S = ('    WordTokenizer w;\n    CharTokenizer ch;\n'
     '    auto show = [](const std::vector<std::string>& v) {\n'
     '        std::string s;\n        for (const std::string& x : v) s += "[" + x + "]";\n        return s;\n    };\n'
     '    (void)w; (void)ch; (void)show;\n')
INC = '#include <type_traits>\n'


@c.test("Tokenizer is abstract (an interface)")
def _():
    got = c.values(['std::is_abstract_v<Tokenizer>', 'std::is_abstract_v<WordTokenizer>'], setup=S, includes=INC)
    same(got, ['true', 'false'], 'std::is_abstract_v for Tokenizer and WordTokenizer')


@c.test("WordTokenizer splits on spaces")
def _():
    got = c.values(['show(w.split("what is C++"))', 'show(w.split("two  spaces"))', 'w.split("   ").size()'], setup=S)
    same(got, ['[what][is][C++]', '[two][spaces]', '0'], 'split of three texts')


@c.test("CharTokenizer makes one token per character, skipping spaces")
def _():
    got = c.values(['show(ch.split("C++"))', 'show(ch.split("a b"))'], setup=S)
    same(got, ['[C][+][+]', '[a][b]'], 'split of "C++" and "a b"')


@c.test("count_tokens works through the interface")
def _():
    got = c.values(['count_tokens(w, "the cat sat down")', 'count_tokens(ch, "the cat sat down")'], setup=S)
    same(got, ['4', '13'], 'count_tokens with each tokenizer')


@c.test("cheapest names the tokenizer with the fewest tokens")
def _():
    got = c.values(['cheapest({&w, &ch}, "hello world")', 'cheapest({&w, &ch}, "a b")', 'cheapest({&ch, &w}, "a b")'],
                   setup=S)
    same(got, ['words', 'words', 'chars'], 'cheapest for three lists (a tie keeps the first)')


c.done()
