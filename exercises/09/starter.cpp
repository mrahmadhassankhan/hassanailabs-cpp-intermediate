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
    // TODO 1: keep in best the position of the largest v[i];
    //         use > so that the first one wins on a tie
    return best;
}

template <typename T>  // TODO 2: give the weights their own type, U
double weighted_sum(const std::vector<T>& values, const std::vector<T>& weights) {
    double sum = 0;
    // TODO 3: add values[i] * weights[i] for every i
    //         (stop at the end of the shorter vector)
    return sum;
}

template <typename Budget>  // TODO 4: Budget is an int VALUE, not a type
bool fits(const std::vector<int>& counts) {
    int total = 0;
    for (int c : counts) total += c;
    return false;  // TODO 5: true when total is Budget or less
}

int main() {
    std::vector<float> scores = {0.12f, 0.91f, 0.40f};
    std::vector<double> weights = {0.5, 0.25, 0.25};
    std::cout << "best score at " << argmax(scores) << "\n";
    std::cout << "weighted sum: " << weighted_sum(weights, weights) << "\n";
    return 0;
}
