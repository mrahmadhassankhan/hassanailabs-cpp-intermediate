// Bonus 28: best of several runs. Compile from this folder:
//   g++ -std=c++20 -O2 -I../../examples/28 bonus-solution.cpp
#include <algorithm>
#include <chrono>
#include <iostream>

#include "fast.hpp"

template <typename F>
long long ms_once(F f) {
    auto t = std::chrono::steady_clock::now();
    f();
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t).count();
}

template <typename F>
long long best_of(int runs, F f, long long* worst = nullptr) {
    long long best = ms_once(f), slow = best;
    for (int i = 1; i < runs; ++i) {
        long long t = ms_once(f);
        best = std::min(best, t);
        slow = std::max(slow, t);
    }
    if (worst) *worst = slow;
    return best;
}

int main() {
    Matrix a(300, 300, 1.5), b(300, 300, 2.0);
    Matrix c;
    long long worst = 0;
    long long best = best_of(5, [&] { c = matmul_ikj(a, b); }, &worst);
    std::cout << "best of 5: " << best << " ms, slowest: " << worst << " ms\n";
}
