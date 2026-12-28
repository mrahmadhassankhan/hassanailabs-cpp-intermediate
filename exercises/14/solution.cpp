// Exercise 14: a next-token toolkit, with no raw loops
//   scale(z, t)        every score divided by the temperature t
//   total(p)           the sum of all values
//   argmax(p)          the position of the largest value, -1 if empty
//   drop_below(p, m)   erase every value smaller than m
//   top_k(p, k)        positions of the k largest values, largest first
// Finish TODO 1 to 5 with <algorithm> and <numeric>, then run:
//   python3 check.py
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

std::vector<double> scale(const std::vector<double>& z, double t) {
    std::vector<double> out(z.size());
    // TODO 1: std::transform z into out, dividing by t
    std::transform(z.begin(), z.end(), out.begin(),
                   [t](double x) { return x / t; });
    return out;
}

double total(const std::vector<double>& p) {
    // TODO 2: std::accumulate (careful with the start value)
    return std::accumulate(p.begin(), p.end(), 0.0);
}

int argmax(const std::vector<double>& p) {
    if (p.empty()) return -1;
    // TODO 3: std::max_element, then turn the iterator into a position
    auto best = std::max_element(p.begin(), p.end());
    return int(best - p.begin());
}

void drop_below(std::vector<double>& p, double m) {
    // TODO 4: std::remove_if, then erase (or std::erase_if)
    std::erase_if(p, [m](double x) { return x < m; });
}

std::vector<int> top_k(const std::vector<double>& p, int k) {
    std::vector<int> ids(p.size());
    std::iota(ids.begin(), ids.end(), 0);   // 0, 1, 2, ...
    k = std::min(k, int(ids.size()));
    // TODO 5: std::partial_sort the first k ids, largest p first
    std::partial_sort(ids.begin(), ids.begin() + k, ids.end(),
                      [&p](int a, int b) { return p[a] > p[b]; });
    ids.resize(k);
    return ids;
}

int main() {
    std::vector<double> z = {1.0, 3.0, 2.0, 0.5};
    for (double x : scale(z, 2.0)) std::cout << x << " ";
    std::cout << "\ntotal " << total({0.5, 0.25, 0.125}) << "\n";
    std::cout << "argmax " << argmax(z) << "\n";
    std::vector<double> p = {0.4, 0.01, 0.3, 0.02, 0.27};
    drop_below(p, 0.05);
    std::cout << "kept " << p.size() << "\n";
    for (int i : top_k({0.1, 0.5, 0.15, 0.25}, 2)) std::cout << i << " ";
    std::cout << "\n";
}
