# Bonus exercise 17: a prompt-cleaning pipeline

Before a model sees a prompt, apps often clean it up in steps. Write `pipeline.cpp` with:

- an abstract class `Step` with `virtual std::string apply(const std::string& text) const = 0;` and a virtual
  destructor;
- three steps: `Lowercase`, `StripPunctuation` (removes every character for which `std::ispunct` is true) and
  `Truncate`, which keeps at most `n` characters (`n` is given to its constructor);
- a `Pipeline` that owns its steps in a `std::vector<std::unique_ptr<Step>>`, with `add(std::unique_ptr<Step>)` and
  `run(text)`, which passes the text through every step in order.

Run `"  Hello, WORLD!!! What is C++???"` through Lowercase, StripPunctuation and Truncate(20). It prints:

```
before: [  Hello, WORLD!!! What is C++???]
after:  [  hello world what i]
3 steps, no delete anywhere
```

A solution is in `bonus-solution.cpp`.
