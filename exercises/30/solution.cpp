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
    double sum = 0.0;
    for (std::size_t i = 0; i < pred.size(); ++i) sum += (pred[i] - target[i]) * (pred[i] - target[i]);
    return sum / static_cast<double>(pred.size());
}

double slope(double w, double x, double y) { return 2.0 * (w * x - y) * x; }

double descend(double w, double grad, double lr) { return w - lr * grad; }

double fit(double x, double y, double lr, int steps) {
    double w = 0.0;
    for (int i = 0; i < steps; ++i) w = descend(w, slope(w, x, y), lr);
    return w;
}

int main() {
    std::cout << mse({0.9, 0.2}, {1.0, 0.0}) << "\n";
    std::cout << fit(2.0, 6.0, 0.05, 50) << "\n";
}
