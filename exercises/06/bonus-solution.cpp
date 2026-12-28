// Bonus exercise 6: king - man + woman, with a Vec class and cosine similarity
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Vec {
public:
    explicit Vec(std::vector<float> xs) : xs_(xs) {}
    Vec& operator+=(const Vec& o) {
        for (std::size_t i = 0; i < xs_.size(); i++) xs_[i] += o.xs_[i];
        return *this;
    }
    Vec& operator-=(const Vec& o) {
        for (std::size_t i = 0; i < xs_.size(); i++) xs_[i] -= o.xs_[i];
        return *this;
    }
    friend Vec operator+(Vec a, const Vec& b) { a += b; return a; }
    friend Vec operator-(Vec a, const Vec& b) { a -= b; return a; }
    friend float dot(const Vec& a, const Vec& b) {
        float sum = 0;
        for (std::size_t i = 0; i < a.xs_.size(); i++) sum += a.xs_[i] * b.xs_[i];
        return sum;
    }
private:
    std::vector<float> xs_;
};

float norm(const Vec& v) { return std::sqrt(dot(v, v)); }
float cosine(const Vec& a, const Vec& b) { return dot(a, b) / (norm(a) * norm(b)); }

int main() {
    Vec king({0.9f, 0.9f, 0.1f}), man({0.1f, 0.9f, 0.1f}), woman({0.1f, 0.1f, 0.9f});
    std::vector<std::string> names = {"queen", "prince", "car"};
    std::vector<Vec> words = {Vec({0.9f, 0.1f, 0.9f}), Vec({0.8f, 0.8f, 0.2f}), Vec({0.1f, 0.2f, 0.1f})};

    Vec guess = king - man + woman;
    std::size_t best = 0;
    for (std::size_t i = 0; i < words.size(); i++) {
        float c = cosine(guess, words[i]);
        std::cout << names[i] << ": " << c << "\n";
        if (c > cosine(guess, words[best])) best = i;
    }
    std::cout << "king - man + woman is closest to " << names[best] << "\n";
    return 0;
}
