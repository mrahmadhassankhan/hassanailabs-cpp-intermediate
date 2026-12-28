# Checks exercise 18. Run: python3 check.py   (checks starter.cpp)   or: python3 check.py solution.cpp
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from _check import Check, same

c = Check(__file__)

CONV = '    auto conv = std::make_shared<Conversation>("trip plan");\n'


@c.test("post adds the message to the conversation")
def _():
    got = c.values(['conv->messages.size()',
                    '(conv->messages.empty() ? std::string("none") : conv->messages[0]->text)',
                    'm.use_count()'], setup=CONV + '    auto m = post(conv, "hi");\n')
    same(got, ['1', 'hi', '2'], 'size, text, use_count')


@c.test("where() reads the title through lock()")
def _():
    got = c.values(['m->where()'], setup=CONV + '    auto m = post(conv, "hi");\n')
    same(got, ['trip plan'], 'm->where()')


@c.test("where() says (closed) once the conversation is gone")
def _():
    got = c.values(['before', 'm->where()'],
                   setup='    std::shared_ptr<Message> m;\n    std::string before;\n    {\n    ' + CONV +
                         '        m = post(conv, "hi");\n        before = m->where();\n    }\n')
    same(got, ['trip plan', '(closed)'], 'before, after')


@c.test("the back link conv_ is a std::weak_ptr")
def _():
    if 'std::weak_ptr<Conversation> conv_' not in c.source():
        raise AssertionError('write: std::weak_ptr<Conversation> conv_;')


@c.test("no cycle, no leak: everything is freed with the conversation")
def _():
    got = c.values(['owners', 'Conversation::alive', 'Message::alive'],
                   setup='    long owners = -1;\n    {\n    ' + CONV +
                         '        post(conv, "a");\n        post(conv, "b");\n        owners = conv.use_count();\n    }\n')
    same(got, ['1', '0', '0'], 'owners, conversations, messages')


c.done()
