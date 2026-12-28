// Bonus exercise 9: softmax<T>() turns scores of any number type into probabilities
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
std::vector<double> softmax(const std::vector<T>& scores) {
    std::vector<double> p;
    double sum = 0;
    for (const T& s : scores) {
        p.push_back(std::exp(static_cast<double>(s)));
        sum += p.back();
    }
    for (double& x : p) x /= sum;
    return p;
}

template <typename T>
void show(const std::vector<std::string>& words, const std::vector<T>& scores) {
    std::vector<double> p = softmax(scores);
    for (size_t i = 0; i < words.size(); i++)
        std::cout << words[i] << " " << std::fixed << std::setprecision(3) << p[i] << "\n";
}

int main() {
    show({"cat", "dog", "fish"}, std::vector<double>{2.0, 1.0, 0.1});
    show({"yes", "no", "maybe"}, std::vector<int>{3, 3, 1});
    return 0;
}
