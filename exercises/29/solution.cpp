// Exercise 29: a neuron layer.
//   TODO 1: relu: x if x is above 0, else 0
//   TODO 2: sigmoid: 1 / (1 + exp(-x))
//   TODO 3: layer_forward: out[j] = b[j] + sum over i of x[i] * w[i][j]   (w is in x out)
//   TODO 4: random_weights: n numbers from a std::mt19937 seeded with `seed`, each in [-1, 1]
// Then run:  python3 check.py
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

double relu(double x) { return x > 0.0 ? x : 0.0; }

double sigmoid(double x) { return 1.0 / (1.0 + std::exp(-x)); }

std::vector<double> layer_forward(const std::vector<double>& x, const std::vector<std::vector<double>>& w, const std::vector<double>& b) {
    std::vector<double> out = b;
    for (std::size_t j = 0; j < out.size(); ++j)
        for (std::size_t i = 0; i < x.size(); ++i) out[j] += x[i] * w[i][j];
    return out;
}

std::vector<double> random_weights(std::size_t n, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    std::vector<double> v(n);
    for (double& x : v) x = dist(gen);
    return v;
}

int main() {
    std::cout << relu(-2) << " " << relu(3) << " " << sigmoid(0) << "\n";
    auto out = layer_forward({1, 2}, {{1, 0}, {0, 1}}, {0.5, -0.5});
    std::cout << out[0] << " " << out[1] << "\n";
    std::cout << random_weights(3, 42).size() << "\n";
}
