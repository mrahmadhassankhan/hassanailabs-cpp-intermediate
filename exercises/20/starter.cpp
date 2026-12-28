// Exercise 20: a model's settings, changed all or nothing.
//   Settings keeps three named numbers: temperature, top_p, max_tokens.
//   set_one(values, key, v) is given: it throws std::invalid_argument for
//   an unknown key or a negative value.
//   TODO 1: get(key) returns the value, or an empty std::optional when
//           the key is unknown
//   TODO 2: apply(updates) sets every update or none of them (the strong
//           guarantee): copy values_, change the copy, then swap
//   TODO 3: get_or(key, fallback) uses value_or
// Then run:  python3 check.py
#include <iostream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Updates = std::vector<std::pair<std::string, double>>;

class Settings {
public:
    std::optional<double> get(const std::string& key) const {
        // TODO 1: std::nullopt when key is not in values_,
        (void)key;
        return 0.0;  // and the value when it is
    }
    void apply(const Updates& updates) {
        // TODO 2: a bad update in the middle leaves values_ half changed.
        for (const auto& u : updates) set_one(values_, u.first, u.second);
        // Change a copy instead, then swap it in.
    }
    double get_or(const std::string& key, double fallback) const {
        (void)key; return fallback;  // TODO 3: get(key), with value_or
    }

private:
    using Values = std::map<std::string, double>;
    static void set_one(Values& values, const std::string& key, double v) {
        auto it = values.find(key);
        if (it == values.end()) throw std::invalid_argument("unknown setting " + key);
        if (v < 0) throw std::invalid_argument(key + " cannot be negative");
        it->second = v;
    }
    Values values_{{"temperature", 0.7}, {"top_p", 0.9}, {"max_tokens", 256}};
};

int main() {
    Settings s;
    try {
        s.apply({{"temperature", 1.5}, {"colour", 1}, {"top_p", 0.5}});
    } catch (const std::exception& e) {
        std::cout << "rejected: " << e.what() << "\n";
    }
    std::cout << "temperature " << s.get_or("temperature", -1) << "\n";
    std::cout << "seed " << s.get_or("seed", 42) << "\n";
}
