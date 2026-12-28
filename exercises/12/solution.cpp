// Exercise 12: count the words of a small corpus, the first step of building a vocabulary.
//   tc.add_text("the cat sat")   splits on spaces and counts every word
//   tc.count("the")              how many times "the" was seen (0 if never)
//   tc.distinct()                how many different words were seen
//   tc.top(2)                    the 2 most frequent words, like "the:3 sat:2";
//                                equal counts go in alphabetical order
// Use the std::unordered_map for the counts and a std::priority_queue<Entry> for top.
// Then run:  python3 check.py
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>

struct Entry {
    int count;
    std::string word;
    // a priority_queue keeps the LARGEST Entry on top: the higher count,
    // and for equal counts the word that comes first in the alphabet
    bool operator<(const Entry& o) const {
        if (count != o.count) return count < o.count;
        return word > o.word;
    }
};

class TokenCounter {
public:
    void add_text(const std::string& text) {
        std::istringstream in(text);
        for (std::string w; in >> w; ) counts_[w]++;
    }
    int count(const std::string& w) const {
        auto it = counts_.find(w);
        return it == counts_.end() ? 0 : it->second;
    }
    int distinct() const { return static_cast<int>(counts_.size()); }
    std::string top(int k) const {
        std::priority_queue<Entry> pq;
        for (const auto& [word, n] : counts_) pq.push({n, word});
        std::string out;
        for (int i = 0; i < k && !pq.empty(); i++) {
            if (i > 0) out += " ";
            out += pq.top().word + ":" + std::to_string(pq.top().count);
            pq.pop();
        }
        return out;
    }
private:
    std::unordered_map<std::string, int> counts_;
};

int main() {
    TokenCounter tc;
    tc.add_text("the cat sat on the mat");
    tc.add_text("the dog sat");
    std::cout << "the: " << tc.count("the") << ", distinct: " << tc.distinct() << "\n";
    std::cout << "top 3: " << tc.top(3) << "\n";
}
