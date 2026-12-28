// Bonus 23: count the words of several texts in parallel with std::jthread
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

std::size_t count_words(const std::string& text) {
    std::istringstream in(text);
    std::string word;
    std::size_t n = 0;
    while (in >> word) ++n;
    return n;
}

int main() {
    std::vector<std::string> docs = {"the cat sat", "a model reads tokens", "one", "hello world again and again",
                                     "tokens are pieces of text", "short text", "a longer document with a few more words", "last"};
    std::vector<std::size_t> counts(docs.size(), 0);
    const std::size_t parts = 3;
    {
        std::vector<std::jthread> pool;
        for (std::size_t p = 0; p < parts; ++p) {
            std::size_t begin = p * docs.size() / parts;
            std::size_t end = (p + 1) * docs.size() / parts;
            pool.emplace_back([&docs, &counts, begin, end] {
                for (std::size_t i = begin; i < end; ++i) counts[i] = count_words(docs[i]);
            });
        }
    }  // the jthreads join here

    std::size_t total = 0;
    bool same = true;
    for (std::size_t i = 0; i < docs.size(); ++i) {
        std::cout << "doc " << i << ": " << counts[i] << "\n";
        total += counts[i];
        if (counts[i] != count_words(docs[i])) same = false;
    }
    std::cout << "total: " << total << " words\n";
    std::cout << "same as the plain loop: " << std::boolalpha << same << "\n";
}
