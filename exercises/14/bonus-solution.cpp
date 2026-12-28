// Bonus 14: softmax at three temperatures, with ranges
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <ranges>
#include <vector>

std::vector<double> softmax(const std::vector<double>& z, double t) {
    double mx = *std::ranges::max_element(z) / t;
    auto e = z | std::views::transform([=](double x) { return std::exp(x / t - mx); });
    std::vector<double> p(e.begin(), e.end());
    double sum = std::accumulate(p.begin(), p.end(), 0.0);
    std::ranges::transform(p, p.begin(), [sum](double x) { return x / sum; });
    return p;
}

int main() {
    std::vector<double> logits = {-0.6, 0.8, -1.2, -1.5, 3.1, 2.4, 1.9, 0.5};
    std::cout << std::fixed;
    for (double t : {0.5, 1.0, 2.0}) {
        auto p = softmax(logits, t);
        auto likely = std::ranges::count_if(p, [](double x) { return x >= 0.025; });
        std::cout << "t = " << std::setprecision(1) << t << ": top " << std::setprecision(3)
                  << *std::ranges::max_element(p) << ", " << likely << " tokens at least 0.025\n";
    }
}
