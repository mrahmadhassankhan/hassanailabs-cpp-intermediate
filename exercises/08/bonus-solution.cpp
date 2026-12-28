// Bonus 8: a Sampler interface, a greedy and a safe sampler, and one generate()
#include <iostream>
#include <string>
#include <vector>

struct Score { std::string word; double score; };

class Sampler {
public:
    virtual ~Sampler() = default;
    virtual std::string name() const = 0;
    virtual std::string pick(const std::vector<Score>& scores) const = 0;
};

class GreedySampler : public Sampler {
public:
    std::string name() const override { return "greedy"; }
    std::string pick(const std::vector<Score>& scores) const override {
        const Score* best = nullptr;
        for (const Score& s : scores)
            if (best == nullptr || s.score > best->score) best = &s;
        return best ? best->word : "";
    }
};

class SafeSampler : public Sampler {
    std::vector<std::string> blocked_;
    bool is_blocked(const std::string& w) const {
        for (const std::string& b : blocked_) if (b == w) return true;
        return false;
    }
public:
    explicit SafeSampler(std::vector<std::string> blocked) : blocked_(blocked) {}
    std::string name() const override { return "safe"; }
    std::string pick(const std::vector<Score>& scores) const override {
        const Score* best = nullptr;
        for (const Score& s : scores)
            if (!is_blocked(s.word) && (best == nullptr || s.score > best->score)) best = &s;
        return best ? best->word : "";
    }
};

void generate(const Sampler& s, const std::vector<std::vector<Score>>& steps) {
    std::cout << s.name() << ":";
    for (const std::vector<Score>& step : steps) std::cout << " " << s.pick(step);
    std::cout << "\n";
}

int main() {
    std::vector<std::vector<Score>> steps = {
        {{"the", 0.5}, {"darn", 0.7}, {"a", 0.2}},
        {{"cat", 0.6}, {"dog", 0.3}},
        {{"sat", 0.4}, {"ran", 0.4}, {"dang", 0.9}}};
    GreedySampler greedy;
    SafeSampler safe({"darn", "dang"});
    generate(greedy, steps);
    generate(safe, steps);
    return 0;
}
