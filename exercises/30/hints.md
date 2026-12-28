# Exercise 30 hints

1. `mse`: loop over the pairs, add `(pred[i] - target[i]) * (pred[i] - target[i])`, and divide by `pred.size()` at the end.
2. `slope`: the loss is `(w * x - y)` squared. The chain rule says: the slope of something squared is `2 * (that thing)`, times the
   slope of the thing inside. Inside is `w * x`, whose slope with respect to `w` is `x`. So `2 * (w * x - y) * x`.
   Check by hand: `w = 0, x = 2, y = 6` gives `2 * (0 - 6) * 2 = -24`. Negative: the loss falls when `w` grows.
3. `descend`: `w - lr * grad`. A negative slope makes `w` grow, a positive slope makes it shrink: always downhill.
4. `fit`: `double w = 0.0;` then a loop that does `w = descend(w, slope(w, x, y), lr);`. After 1 step with `x = 2, y = 6, lr = 0.05`
   it must be 1.2 (that is `0 - 0.05 * -24`).
