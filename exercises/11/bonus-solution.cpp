// Bonus 11: one cosine() for every container that holds floating-point numbers
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

// An Embedding is a container of floating-point numbers that has
// .size() and [i]: std::vector<float>, std::array<double, 3>, ...
template <typename V>
concept Embedding = requires(const V& v, std::size_t i) {
    typename V::value_type;                          // a type requirement
    requires std::floating_point<typename V::value_type>;   // nested
    { v.size() } -> std::convertible_to<std::size_t>;      // compound
    v[i];                                            // a simple one
};

template <Embedding V>
double cosine(const V& a, const V& b) {
    double ab = 0, aa = 0, bb = 0;
    for (std::size_t i = 0; i < a.size() && i < b.size(); i++) {
        ab += a[i] * b[i];
        aa += a[i] * a[i];
        bb += b[i] * b[i];
    }
    if (aa == 0 || bb == 0) return 0.0;
    return ab / (std::sqrt(aa) * std::sqrt(bb));
}

int main() {
    std::vector<float> q{0.9f, 0.1f, 0.3f}, d{0.8f, 0.2f, 0.4f};
    std::array<double, 3> x{1.0, 0.0, 0.0}, y{0.0, 1.0, 0.0};
    std::deque<float> e{0.5f, 0.5f}, f{0.5f, 0.5f};
    std::cout << "vector<float>:    " << cosine(q, d) << "\n";
    std::cout << "array<double, 3>: " << cosine(x, y) << "\n";
    std::cout << "deque<float>:     " << cosine(e, f) << "\n";
    std::cout << std::boolalpha;
    std::cout << "Embedding<std::string>:      " << Embedding<std::string> << "\n";
    std::cout << "Embedding<std::vector<int>>: " << Embedding<std::vector<int>> << "\n";
}
