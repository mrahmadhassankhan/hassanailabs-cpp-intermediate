# Bonus exercise 29: a softer step

In `leaky.cpp`, write `double leaky_relu(double x, double slope)`. It returns `x` when `x > 0`, and `slope * x` otherwise.
Print `leaky_relu` for `x` from -4 to 4 in steps of 2 with a slope of 0.1. It prints:

```
  -4   -0.4
  -2   -0.2
   0    0.0
   2    2.0
   4    4.0
```

Why does it help? A plain ReLU gives 0 for every negative input, and its slope there is 0, so a neuron that is always negative
can stop learning (a "dead" neuron). A small slope keeps a little signal flowing. A solution is in `bonus-solution.cpp`.
