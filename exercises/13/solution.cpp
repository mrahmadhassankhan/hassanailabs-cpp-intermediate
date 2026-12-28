// Exercise 13: tools for a reply ranker, with lambdas and <algorithm>
//   count_long(r, n)    how many replies have at least n characters
//   rank(r)             best score first; equal scores keep their order
//   first_with(r, w)    the text of the first reply that contains w,
//                       or "(none)"
//   make_filter(min)    a std::function that answers true when a
//                       reply's score is at least min
// Finish TODO 1 to 4, then run:  python3 check.py
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Reply {
    std::string text;
    double score;
};

long count_long(const std::vector<Reply>& r, std::size_t n) {
    // TODO 1: std::count_if with a lambda that captures n
    auto longer = [n](const Reply& x) { return x.text.size() >= n; };
    return std::count_if(r.begin(), r.end(), longer);
}

void rank(std::vector<Reply>& r) {
    // TODO 2: std::stable_sort with a comparator: higher score first
    std::stable_sort(r.begin(), r.end(),
        [](const Reply& a, const Reply& b) { return a.score > b.score; });
}

std::string first_with(const std::vector<Reply>& r,
                       const std::string& w) {
    // TODO 3: std::find_if; x.text contains w when
    //         x.text.find(w) != std::string::npos
    auto it = std::find_if(r.begin(), r.end(), [&w](const Reply& x) {
        return x.text.find(w) != std::string::npos;
    });
    return it == r.end() ? "(none)" : it->text;
}

std::function<bool(const Reply&)> make_filter(double min) {
    // TODO 4: return a lambda that captures min BY VALUE
    auto keep = [min](const Reply& x) { return x.score >= min; };
    return keep;
}

int main() {
    std::vector<Reply> replies = {{"Sure!", 0.4},
                                  {"Your refund is on its way.", 0.9},
                                  {"Please send the order number.", 0.7},
                                  {"Refunds take 5 days.", 0.9}};
    rank(replies);
    for (const Reply& x : replies)
        std::cout << x.score << "  " << x.text << "\n";
    std::cout << "long: " << count_long(replies, 20) << "\n";
    std::cout << "order: " << first_with(replies, "order") << "\n";
    auto good = make_filter(0.8);
    std::cout << "good: "
              << std::count_if(replies.begin(), replies.end(), good) << "\n";
}
