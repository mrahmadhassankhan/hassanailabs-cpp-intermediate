// Bonus exercise 1: model cards with private data, members defined with ::, and a pointer result
#include <iostream>
#include <string>

class ModelCard {
public:
    bool set(const std::string& n, double b, double bytes);
    double memory_gb();
    std::string get_name();
private:
    std::string name = "?";
    double billions = 1;
    double bytes_per_weight = 2;
};

bool ModelCard::set(const std::string& n, double b, double bytes) {
    bool bytes_ok = bytes == 0.5 || bytes == 1 || bytes == 2 || bytes == 4;
    if (n.empty() || b <= 0 || !bytes_ok) return false;
    name = n;
    billions = b;
    bytes_per_weight = bytes;
    return true;
}

double ModelCard::memory_gb() {
    return billions * bytes_per_weight;   // 1 billion weights x bytes = GB
}

std::string ModelCard::get_name() {
    return name;
}

ModelCard* largest_that_fits(ModelCard* cards, int n, double limit_gb) {
    ModelCard* best = nullptr;
    for (int i = 0; i < n; i++) {
        ModelCard* c = &cards[i];
        if (c->memory_gb() > limit_gb) continue;
        if (best == nullptr || c->memory_gb() > best->memory_gb()) best = c;
    }
    return best;
}

int main() {
    ModelCard cards[4];
    cards[0].set("tiny-1b", 1, 2);
    cards[1].set("small-7b", 7, 0.5);
    cards[2].set("medium-13b", 13, 2);
    cards[3].set("big-70b", 70, 0.5);
    for (ModelCard& c : cards) std::cout << c.get_name() << ": " << c.memory_gb() << " GB\n";
    std::cout << "set(-3 billion): " << (cards[0].set("bad", -3, 2) ? "kept" : "refused") << "\n";
    for (double limit : {8.0, 1.0}) {
        ModelCard* best = largest_that_fits(cards, 4, limit);
        std::cout << "largest that fits in " << limit << " GB: "
                  << (best ? best->get_name() : "none") << "\n";
    }
    return 0;
}
