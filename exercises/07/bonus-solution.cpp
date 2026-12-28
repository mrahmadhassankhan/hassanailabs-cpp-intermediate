// Bonus exercise 7: an ensemble of three review classifiers in one vector of base pointers
#include <iostream>
#include <string>
#include <vector>

class Classifier {
public:
    virtual std::string name() const { return "classifier"; }
    virtual std::string vote(const std::string&) const { return "good"; }
    virtual ~Classifier() = default;
};

class KeywordClassifier : public Classifier {
public:
    std::string name() const override { return "keywords"; }
    std::string vote(const std::string& r) const override {
        for (const char* w : {"broken", "slow", "refund"})
            if (r.find(w) != std::string::npos) return "bad";
        return "good";
    }
};

class ExclaimClassifier : public Classifier {
public:
    std::string name() const override { return "exclaim"; }
    std::string vote(const std::string& r) const override {
        return r.find('!') != std::string::npos ? "good" : "bad";
    }
};

class LengthClassifier : public Classifier {
public:
    std::string name() const override { return "length"; }
    std::string vote(const std::string& r) const override {
        return r.size() >= 20 ? "good" : "bad";
    }
};

int main() {
    KeywordClassifier k;
    ExclaimClassifier e;
    LengthClassifier l;
    std::vector<const Classifier*> models{&k, &e, &l};
    std::vector<std::string> reviews{"Love it, works great!", "broken after a day",
                                     "slow but it does the job well"};
    for (const std::string& r : reviews) {
        std::cout << "\"" << r << "\"\n ";
        int good = 0;
        for (const Classifier* c : models) {
            std::string v = c->vote(r);          // a virtual call: each model in its own way
            if (v == "good") good++;
            std::cout << " " << c->name() << ": " << v << " ";
        }
        std::cout << " -> " << (good * 2 > static_cast<int>(models.size()) ? "good" : "bad") << "\n";
    }
    return 0;
}
