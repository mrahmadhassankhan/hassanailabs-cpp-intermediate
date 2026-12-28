# Bonus exercise 19: an agent's tool runner

An agent asks for tool calls such as `add 2 3`. Write `tools.cpp` with:

- `UnknownTool`: derives from `std::runtime_error`, message `unknown tool: <name>`.
- `MathError`: derives from `std::runtime_error`, for example `cannot divide by 0`.
- `int run_tool(const std::string& name, int a, int b)`: `add`, `mul` and `div` (`div` by 0 throws `MathError`); any
  other name throws `UnknownTool`.
- `int logged_run(...)`: calls `run_tool` inside `try`, prints `log: <what()>` for any `std::exception`, and rethrows
  it with `throw;`.

In `main`, run these calls in order: `add 2 3`, `div 7 0`, `mul 4 5`, `search 1 2`, `add 1 1`. Skip a `MathError` and
go on, but stop the whole run at the first `UnknownTool`. It prints:

```
add 2 3 = 5
log: cannot divide by 0
div 7 0 skipped
mul 4 5 = 20
log: unknown tool: search
stopped: unknown tool: search
```

A solution is in `bonus-solution.cpp`.
