# Bonus exercise 13: a tiny tool router

AI agents call **tools**: the model writes the name of a tool and its input, and the program runs the matching
function. Write `router.cpp` with a `std::map<std::string, std::function<std::string(const std::string&)>>` named
`tools`, filled with three lambdas:

- `upper`: the input in capital letters (use `std::toupper` on each character, through `unsigned char`)
- `words`: the number of words, counted with `std::count` of spaces, plus 1, as text (`std::to_string`)
- `reverse`: the input backwards (`std::reverse` from `<algorithm>` on a copy)

Then run these fixed tool calls, each written as `name:input`. Split each one at the first `:` with `find` and
`substr`, look the name up with `tools.find(name)`, and print the result, or `unknown tool: name` when it is missing:

```
upper:refund approved
words:the cat sat on the mat
reverse:stressed
weather:Paris
```

It prints:

```
upper -> REFUND APPROVED
words -> 6
reverse -> desserts
unknown tool: weather
```

A solution is in `bonus-solution.cpp`. No model is involved: the four calls are fixed strings, the same shape a real
agent framework receives from a model.
