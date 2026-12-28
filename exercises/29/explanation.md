# Exercise 29 explained

**A neuron** takes inputs `x`, multiplies each by its own weight, adds them up, and adds a bias: `sum = b + x0*w0 + x1*w1 + ...`.
It then passes the sum through an **activation function**.

**ReLU** (`max(0, x)`) keeps positive numbers and turns negative ones into zero. It is cheap, and it lets a network bend straight
lines into curves. **Sigmoid** squeezes any number into the range 0 to 1: very negative gives almost 0, zero gives exactly 0.5,
very positive gives almost 1. That makes it useful for "how likely" outputs.

**A layer** is many neurons looking at the same inputs. `layer_forward` computes one sum for each neuron. With the Matrix of lesson
27, the whole layer is one line, `x * w + b`, and a whole batch goes through at once. This exercise uses plain vectors so you
can see the sums.

**Random weights.** If all weights start equal, all neurons compute the same thing and learn the same thing. Random starting
weights break that tie. A `std::mt19937` is a good, fast pseudo-random generator. Seeding it with a fixed number makes a run
**repeatable**: the same seed gives the same weights, so a bug can be reproduced. A new seed gives a new network.
