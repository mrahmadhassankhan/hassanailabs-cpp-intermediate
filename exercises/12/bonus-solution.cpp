// Bonus 12: the first step of byte-pair encoding: count pairs of neighbouring letters
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <utility>

struct PairCount {
    int count;
    std::string pair;
    // largest on top: the higher count, then the pair first in the alphabet
    bool operator<(const PairCount& o) const {
        if (count != o.count) return count < o.count;
        return pair > o.pair;
    }
};

int main() {
    std::istringstream corpus("low lower lowest newer wider new");
    std::map<std::pair<char, char>, int> pairs;
    for (std::string w; corpus >> w; )
        for (std::size_t i = 0; i + 1 < w.size(); i++)
            pairs[{w[i], w[i + 1]}]++;
    std::cout << pairs.size() << " different pairs\n";

    std::priority_queue<PairCount> best;
    for (const auto& [p, n] : pairs) best.push({n, std::string{p.first, p.second}});
    std::cout << "merge first: " << best.top().pair << "\n";
    for (int i = 0; i < 5 && !best.empty(); i++) {
        std::cout << best.top().pair << " " << best.top().count << "\n";
        best.pop();
    }
}
