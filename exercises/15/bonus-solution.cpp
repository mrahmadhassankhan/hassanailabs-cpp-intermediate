// Bonus exercise 15: swap two 40 MB models with three copies, then with three moves
#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Model {
    std::string name;
    std::vector<float> weights;
};

using Clock = std::chrono::steady_clock;
double ms_since(Clock::time_point t0) {
    std::chrono::duration<double, std::milli> d = Clock::now() - t0;
    return d.count();
}

int main() {
    Model a{"tutor", std::vector<float>(10'000'000, 0.25f)};
    Model b{"coder", std::vector<float>(10'000'000, 0.75f)};

    auto t0 = Clock::now();
    Model tmp = a;                      // three copies
    a = b;
    b = tmp;
    std::cout << "copy swap: " << ms_since(t0) << " ms, a is " << a.name << "\n";

    t0 = Clock::now();
    Model tmp2 = std::move(a);          // three moves
    a = std::move(b);
    b = std::move(tmp2);
    std::cout << "move swap: " << ms_since(t0) << " ms, a is " << a.name << "\n";

    t0 = Clock::now();
    std::swap(a, b);                    // std::swap moves too
    std::cout << "std::swap: " << ms_since(t0) << " ms, a is " << a.name << "\n";
    return 0;
}
