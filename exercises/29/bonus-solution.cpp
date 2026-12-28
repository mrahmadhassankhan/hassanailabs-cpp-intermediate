// Bonus 29: leaky ReLU.
#include <format>
#include <iostream>

double leaky_relu(double x, double slope) { return x > 0.0 ? x : slope * x; }

int main() {
    for (int i = -4; i <= 4; i += 2) std::cout << std::format("{:>4} {:>6.1f}\n", i, leaky_relu(i, 0.1));
}
