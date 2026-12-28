// Bonus 17: a Pipeline owns its prompt-cleaning steps through unique_ptr
#include <cctype>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Step {
public:
    virtual ~Step() = default;
    virtual std::string apply(const std::string& text) const = 0;
};

class Lowercase : public Step {
public:
    std::string apply(const std::string& text) const override {
        std::string out = text;
        for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return out;
    }
};

class StripPunctuation : public Step {
public:
    std::string apply(const std::string& text) const override {
        std::string out;
        for (char c : text)
            if (!std::ispunct(static_cast<unsigned char>(c))) out += c;
        return out;
    }
};

class Truncate : public Step {
public:
    explicit Truncate(std::size_t n) : n_(n) {}
    std::string apply(const std::string& text) const override { return text.substr(0, n_); }
private:
    std::size_t n_;
};

class Pipeline {
public:
    void add(std::unique_ptr<Step> s) { steps_.push_back(std::move(s)); }
    std::string run(std::string text) const {
        for (const std::unique_ptr<Step>& s : steps_) text = s->apply(text);
        return text;
    }
    std::size_t size() const { return steps_.size(); }
private:
    std::vector<std::unique_ptr<Step>> steps_;
};

int main() {
    Pipeline p;
    p.add(std::make_unique<Lowercase>());
    p.add(std::make_unique<StripPunctuation>());
    p.add(std::make_unique<Truncate>(20));
    std::string prompt = "  Hello, WORLD!!! What is C++???";
    std::cout << "before: [" << prompt << "]\n";
    std::cout << "after:  [" << p.run(prompt) << "]\n";
    std::cout << p.size() << " steps, no delete anywhere\n";
}
