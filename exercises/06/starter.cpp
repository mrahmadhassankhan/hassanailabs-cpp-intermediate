// Exercise 6: the operators of Usage, the token counts of one AI request.
//   u += other     adds the prompt and the reply tokens
//   a + b          a non-member, built on +=
//   u * n, n * u   the usage of n identical requests
//   <, >, ==       compare the TOTAL number of tokens
// Then run:  python3 check.py
#include <algorithm>
#include <compare>
#include <iostream>
#include <vector>

class Usage {
public:
    Usage(int prompt, int reply) : prompt_(prompt), reply_(reply) {}
    int prompt() const { return prompt_; }
    int reply() const { return reply_; }
    int total() const { return prompt_ + reply_; }
    Usage& operator+=(const Usage& o) {
        // TODO 1: add o.prompt_ to prompt_
        //         and o.reply_ to reply_
        return *this;
    }
    friend Usage operator*(const Usage& u, int n) {                 // u * n
        return u;   // TODO 2: multiply both counts by n
    }
    friend Usage operator*(int n, const Usage& u) { return u; }  // TODO 3: u * n
    auto operator<=>(const Usage&) const { return std::strong_ordering::equal; }  // TODO 4
    bool operator==(const Usage&) const { return false; }  // TODO 4: compare total()

private:
    int prompt_, reply_;
};

Usage operator+(Usage a, const Usage& b) {
    // TODO 5: a is a copy: add b to it with +=
    return a;
}

int main() {
    std::vector<Usage> day = {Usage(300, 200), Usage(10, 5), Usage(100, 80)};
    Usage sum(0, 0);
    for (const Usage& u : day) sum += u;
    std::cout << "today: " << sum.total() << " tokens\n";
    std::sort(day.begin(), day.end());
    std::cout << "cheapest: " << day[0].total() << " tokens, a week of it: "
              << (7 * day[0]).total() << " tokens\n";
    return 0;
}
