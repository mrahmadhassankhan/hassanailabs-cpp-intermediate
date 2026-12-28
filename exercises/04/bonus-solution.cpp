// Bonus 4: an RAII Transaction rolls a chat history back unless committed
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Transaction {
public:
    explicit Transaction(std::vector<std::string>& history)
        : history_(history), old_size_(history.size()) {}
    ~Transaction() {
        if (!committed_) history_.resize(old_size_);  // roll back
    }
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;
    void commit() { committed_ = true; }
private:
    std::vector<std::string>& history_;
    std::size_t old_size_;
    bool committed_ = false;
};

void add_batch(std::vector<std::string>& history, const std::vector<std::string>& batch) {
    Transaction t(history);
    for (const std::string& m : batch) {
        if (m.empty()) throw std::invalid_argument("empty message");
        history.push_back(m);
    }
    t.commit();
}

int main() {
    std::vector<std::string> history = {"system: be brief"};
    add_batch(history, {"user: hi", "assistant: hello"});
    std::cout << "added 2, history has " << history.size() << " messages\n";
    try {
        add_batch(history, {"user: one", "", "user: three"});
    } catch (const std::exception& e) {
        std::cout << "error: " << e.what() << ", history has " << history.size() << " messages\n";
    }
    for (const std::string& m : history) std::cout << m << "\n";
}
