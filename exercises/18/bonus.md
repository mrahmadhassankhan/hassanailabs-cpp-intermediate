# Bonus exercise 18: training listeners that may disappear

A training loop reports its progress to listeners: a logger, a progress bar, a chart. A listener can be closed at any
time, and the loop must not keep it alive or call a listener that is gone. Write `listeners.cpp` with:

- a `Listener` base class with a virtual destructor and `virtual void on_epoch(int epoch, double loss) = 0;`;
- two listeners: `Logger`, which prints `log: epoch E loss L`, and `Best`, which remembers the lowest loss it has seen
  and prints it from its destructor;
- a `TrainingLoop` that keeps its listeners as `std::vector<std::weak_ptr<Listener>>`, with `subscribe`,
  `epoch(e, loss)` and `size()`. `epoch` locks each listener, calls `on_epoch` on the ones still alive, and erases
  the expired ones;
- in `main`, run the epochs in a loop, and close the logger (reset its last `shared_ptr`) after epoch 2.

Use the fixed losses `0.90, 0.55, 0.42, 0.40` (a practice run: no real training). It prints:

```
log: epoch 1 loss 0.9
log: epoch 2 loss 0.55
logger closed
listeners left: 1
best loss: 0.4
```

A solution is in `bonus-solution.cpp`.
