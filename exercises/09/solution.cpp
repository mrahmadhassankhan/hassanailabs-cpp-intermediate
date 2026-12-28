// Exercise 9: function templates for a tiny AI toolkit.
//   argmax(v)             the position of the largest value (the first one on
//                         a tie), or -1 when v is empty; for a vector of ANY type
//   weighted_sum(v, w)    v[0]*w[0] + v[1]*w[1] + ...  where v and w may hold
//                         DIFFERENT types (int values, double weights)
//   fits<Budget>(counts)  true when the token counts add up to Budget or less
// Then run:  python3 check.py
#include <iostream>
#include <string>
#include <vector>

template <typename T>
int argmax(const std::vector<T>& v) {
    int best = -1;
    for (int i = 0; i < static_cast<int>(v.size()); i++)
        if (best == -1 || v[i] > v[best]) best = i;
    return best;
}

template <typename T, typename U>
double weighted_sum(const std::vector<T>& values, const std::vector<U>& weights) {
    double sum = 0;
    for (size_t i = 0; i < values.size() && i < weights.size(); i++)
        sum += values[i] * weights[i];
    return sum;
}

template <int Budget>
bool fits(const std::vector<int>& counts) {
    int total = 0;
    for (int c : counts) total += c;
    return total <= Budget;
}

int main() {
    std::vector<float> scores = {0.12f, 0.91f, 0.40f};
    std::vector<double> weights = {0.5, 0.25, 0.25};
    std::cout << "best score at " << argmax(scores) << "\n";
    std::cout << "weighted sum: " << weighted_sum(weights, weights) << "\n";
    return 0;
}
