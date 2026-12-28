# Bonus exercise 30: stop when it is good enough

In `until.cpp`, write `int epochs_until(double x, double y, double lr, double target_loss)` that runs gradient descent from
`w = 0`, one step per epoch, and returns how many epochs it took for the loss `(w * x - y)` squared to drop **below** `target_loss`
(0 if it already is). Give up and return -1 after 100000 epochs, so a bad learning rate cannot loop forever.

Try `epochs_until(2, 6, 0.05, 0.001)`, and `epochs_until(2, 6, 0.3, 0.001)`. The first finishes quickly. The second never
does, and returns -1. Print both. A solution is in `bonus-solution.cpp`.

It prints:

```
lr 0.05: 11 epochs
lr 0.3:  -1 epochs
```
