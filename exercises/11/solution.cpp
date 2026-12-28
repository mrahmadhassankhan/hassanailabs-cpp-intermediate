// Exercise 11: concepts for a small model-scoring toolkit.
//   Numeric      any integer or floating-point type, but NOT bool
//   mean(v)      the average of a vector of Numeric scores
//   HasSize      a type whose objects have a .size()
//   total_size   adds up the sizes of messages for a context budget
// Finish TODO 1 to 3, then run:  python3 check.py
#include <concepts>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// TODO 1: accept every integer and floating-point type, except bool
//         (hint: std::same_as<T, bool> is true only for bool)
template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>)
                  && !std::same_as<T, bool>;

// TODO 2: use the short form, template <Numeric T>, so that
//         mean(std::vector<std::string>) is rejected
template <Numeric T>
double mean(const std::vector<T>& v) {
    if (v.empty()) return 0.0;
    double sum = 0;
    for (const T& x : v) sum += x;
    return sum / v.size();
}

// TODO 3: a requires expression: x.size() must compile for a const T& x
template <typename T>
concept HasSize = requires(const T& x) { x.size(); };

template <HasSize T>
std::size_t total_size(const std::vector<T>& items) {
    std::size_t n = 0;
    for (const T& x : items) n += x.size();
    return n;
}

int main() {
    std::vector<double> scores{0.9, 0.7, 0.8};
    std::vector<int> votes{3, 5, 4};
    std::cout << mean(scores) << " " << mean(votes) << "\n";
    std::cout << std::boolalpha << Numeric<float> << " "
              << Numeric<bool> << " " << HasSize<std::string> << "\n";
}
