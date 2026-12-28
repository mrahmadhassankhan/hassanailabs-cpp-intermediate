// Bonus 16: a Context that follows the rule of zero
#include <iostream>
#include <string>
#include <vector>

class Context {
public:
    void add(int id) { ids_.push_back(id); }
    void keep_last(int max) {
        int extra = static_cast<int>(ids_.size()) - max;
        if (extra > 0) ids_.erase(ids_.begin(), ids_.begin() + extra);
    }
    void print(const std::string& name) const {
        std::cout << name;
        for (int id : ids_) std::cout << " " << id;
        std::cout << "\n";
    }
private:
    std::vector<int> ids_;   // no special members: the vector copies and frees itself
};

int main() {
    Context full;
    for (int id : {101, 2023, 2003, 1037, 3231, 102}) full.add(id);
    Context window = full;   // a deep copy, written by the compiler
    window.keep_last(3);
    full.print("full:  ");
    window.print("window:");
    return 0;
}
