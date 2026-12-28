// Exercise 3: token stats for chat replies.
// TokenStats adds up the tokens of each reply. Complete it:
//   add(n)        add n tokens (one more reply), and return *this
//                 so calls chain: s.add(10).add(20)
//   total()       const: count this call in total_calls, return sum
//   average()     const: sum / count as a double, or 0 when count is 0
//   over_limit()  const: true when sum is more than the limit
// limit is a const data member, total_calls is mutable.
// Then run:  python3 check.py
#include <iostream>

class TokenStats {
public:
    TokenStats(int max) : limit(max) {}

    // how many times total() was called (already done)
    int reads() const { return total_calls; }

    // the limit (already done)
    int get_limit() const { return limit; }

    // ---------------------------------------------------
    // add n tokens; return the object itself, by reference
    // ---------------------------------------------------
    TokenStats& add(int tokens) {
        // TODO 1: add tokens to sum, and 1 to count
        //         (two lines)
        return *this;
    }

    int total() const {
        // TODO 2: add 1 to total_calls, then return sum
        return 0;
    }

    double average() const {
        // TODO 3: 0 when count is 0, else sum / count as a double
        return 0;
    }

    bool over_limit() const {
        return false;  // TODO 4: true when sum > limit
    }

private:
    const int limit;              // set once, never changed
    int sum = 0;                  // tokens of all replies
    int count = 0;                // number of replies
    mutable int total_calls = 0;  // changed even by const total()
};

int main() {
    TokenStats stats(100);
    stats.add(40).add(25).add(50);
    const TokenStats& view = stats;
    std::cout << "total: " << view.total() << "\n";
    std::cout << "average: " << view.average() << "\n";
    std::cout << "over the limit of " << view.get_limit() << "? "
              << (view.over_limit() ? "yes" : "no") << "\n";
    std::cout << "total() was called " << view.reads() << " time(s)\n";
}
