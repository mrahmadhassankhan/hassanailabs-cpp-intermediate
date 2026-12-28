# Bonus exercise 2: generation settings that are always valid

A model reads a few settings for every request. Write `settings.cpp` with two classes.

**GenerationSettings**, with private `temperature`, `top_k` and `max_tokens`:

- `GenerationSettings(double temperature, int top_k, int max_tokens)` checks everything in one place and throws
  `std::invalid_argument` when the temperature is outside 0 to 2, `top_k` is below 1, or `max_tokens` is below 1.
- `GenerationSettings()` delegates with 0.7, 40 and 256.
- `explicit GenerationSettings(int max_tokens)` delegates with 0.7, 40 and that limit; it is explicit, so a plain
  `int` never turns into settings by accident.
- a `describe()` member function that returns the settings as text.

**RequestLog**: its constructor prints `start: <name>` and its destructor prints `done:  <name>`.

In `main`, run three requests, each inside its own block with a `RequestLog`, and catch the bad one. It prints
exactly:

```
start: default
  temperature 0.7, top_k 40, max_tokens 256
done:  default
start: short answer
  temperature 0.7, top_k 40, max_tokens 32
done:  short answer
start: too hot
done:  too hot
refused: temperature must be 0 to 2
```

Notice that `done:  too hot` is printed BEFORE `refused`: the exception leaves the block, so the log's destructor runs
first. A solution is in `bonus-solution.cpp`.
