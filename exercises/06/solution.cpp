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
        prompt_ += o.prompt_;
        reply_ += o.reply_;
        return *this;
    }
    friend Usage operator*(const Usage& u, int n) {                 // u * n
        return Usage(u.prompt_ * n, u.reply_ * n);
    }
    friend Usage operator*(int n, const Usage& u) { return u * n; }  // n * u
    auto operator<=>(const Usage& o) const { return total() <=> o.total(); }
    bool operator==(const Usage& o) const { return total() == o.total(); }

private:
    int prompt_, reply_;
};

Usage operator+(Usage a, const Usage& b) {
    a += b;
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
