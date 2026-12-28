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
        for (std::string w; in >> w; ) {}   // TODO 1: count w in counts_
    }
    int count(const std::string& w) const {
        // TODO 2: find w in counts_: its count, or 0 if it is not there
        return w.empty() ? -1 : 0;          // replace this line
    }
    int distinct() const { return 0; }     // TODO 3: the number of keys
    std::string top(int k) const {
        std::priority_queue<Entry> pq;
        // TODO 4: push an Entry {count, word} for every word in counts_
        std::string out;
        for (int i = 0; i < k && !pq.empty(); i++) {
            // TODO 5: add " " before every entry but the first, then add
            //         pq.top().word, ":" and std::to_string(pq.top().count)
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
