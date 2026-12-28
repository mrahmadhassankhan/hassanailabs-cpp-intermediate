// Exercise 28: fast matrix multiplication.
//   TODO 1: multiply_ikj: a is n x k, b is k x m, both flat row-major. Loop order i, then k, then j.
//   TODO 2: row_range: the rows [first, last) that thread p of `parts` should do.
//   TODO 3: elapsed_ms: run f() and return the milliseconds it took (std::chrono::steady_clock).
// Then run:  python3 check.py
#include <chrono>
#include <iostream>
#include <utility>
#include <vector>

std::vector<double> multiply_ikj(const std::vector<double>& a, const std::vector<double>& b, std::size_t n, std::size_t k, std::size_t m) {
    // TODO 1: c is n*m zeros; for i, for p in 0..k, for j: c[i*m+j] += a[i*k+p] * b[p*m+j]
    (void)a;
    (void)b;
    (void)k;
    return std::vector<double>(n * m, -1.0);
}

std::pair<std::size_t, std::size_t> row_range(std::size_t rows, unsigned parts, unsigned p) {
    // TODO 2: first = p * rows / parts, last = (p + 1) * rows / parts
    (void)rows;
    (void)parts;
    (void)p;
    return {0, 0};
}

template <typename F>
long long elapsed_ms(F f) {
    // TODO 3: note steady_clock::now(), call f(), note it again, return the difference in milliseconds
    f();
    return 0;
}

int main() {
    std::vector<double> a = {1, 2, 3, 4, 5, 6};        // 2x3
    std::vector<double> b = {7, 8, 9, 10, 11, 12};     // 3x2
    for (double x : multiply_ikj(a, b, 2, 3, 2)) std::cout << x << " ";
    std::cout << "\n";
    auto r = row_range(10, 4, 1);
    std::cout << "thread 1 does rows " << r.first << " to " << r.second << "\n";
}
