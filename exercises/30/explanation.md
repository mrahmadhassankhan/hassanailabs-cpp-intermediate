# Exercise 30 explained

**The loss** says how wrong the model is. **Mean squared error** takes each error (prediction minus target), squares it so that
negatives do not cancel positives and big errors count much more, and averages. Perfect is 0.

**The slope** tells us which way is downhill. The loss for one example is `(w * x - y)` squared. By the **chain rule**, the slope of
a function inside another function is the product of the two slopes: the outside slope (`2 * (w * x - y)`) times the inside
slope (`x`). That is all backpropagation is: apply the chain rule layer by layer, from the loss back to every weight.

**Gradient descent** repeats one move: step against the slope. `w = w - lr * slope`. The **learning rate** `lr` sets the step size.
Too small and learning crawls. Too large and the steps jump over the bottom and the loss grows (for `(2w - 6)` squared, a rate of
0.3 blows up, while 0.05 settles on 3).

`fit(2, 6, 0.05, 50)` asks: which `w` makes `w * 2` equal `6`? Gradient descent finds 3 without being told. A neural network does
the same, with thousands of weights at once, and `x * w` replaced by layers of matrix products.
