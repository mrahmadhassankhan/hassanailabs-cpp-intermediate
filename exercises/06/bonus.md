# Bonus exercise 6: king - man + woman

Word vectors have a famous trick: `king - man + woman` lands close to `queen`. Try it with tiny made-up vectors of
three numbers each (real ones have hundreds):

```
king  0.9 0.9 0.1     man   0.1 0.9 0.1     woman 0.1 0.1 0.9
queen 0.9 0.1 0.9     prince 0.8 0.8 0.2    car   0.1 0.2 0.1
```

Write `analogy.cpp` with the Vec class of the lesson, and add:

1. a binary `operator-` (build it on a `-=`, like `+` is built on `+=`);
2. `norm(v)`, the square root of `dot(v, v)`;
3. `cosine(a, b)`, which is `dot(a, b) / (norm(a) * norm(b))`.

Compute `king - man + woman`, then print the cosine with queen, prince and car, and the closest word. Queen should win.

A solution is in `bonus-solution.cpp`.
