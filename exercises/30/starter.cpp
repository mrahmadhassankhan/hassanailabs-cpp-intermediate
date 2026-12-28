// Exercise 30: learn one weight by gradient descent.
// The model is prediction = w * x. The loss for one example is (w * x - y) squared.
//   TODO 1: mse: the mean of (prediction - target) squared over all pairs
//   TODO 2: slope: the chain rule gives d loss / d w = 2 * (w * x - y) * x
//   TODO 3: descend: one step downhill: w - lr * grad
//   TODO 4: fit: start at w = 0, repeat `steps` times: w = descend(w, slope(w, x, y), lr). Return w.
// Then run:  python3 check.py
#include <iostream>
#include <vector>

double mse(const std::vector<double>& pred, const std::vector<double>& target) {
    // TODO 1: add up (pred[i] - target[i]) squared, then divide by the number of pairs
    (void)target;
    return pred.empty() ? 0.0 : -1.0;
}

double slope(double w, double x, double y) {
    // TODO 2: 2 * (w * x - y) * x
    (void)w;
    (void)x;
    (void)y;
    return 0.0;
}

double descend(double w, double grad, double lr) {
    // TODO 3: step against the slope
    (void)grad;
    (void)lr;
    return w;
}

double fit(double x, double y, double lr, int steps) {
    // TODO 4: w starts at 0; repeat `steps` times: w = descend(w, slope(w, x, y), lr)
    (void)x;
    (void)y;
    (void)lr;
    (void)steps;
    return 0.0;
}

int main() {
    std::cout << mse({0.9, 0.2}, {1.0, 0.0}) << "\n";
    std::cout << fit(2.0, 6.0, 0.05, 50) << "\n";
}
