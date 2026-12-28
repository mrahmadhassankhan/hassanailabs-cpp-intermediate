// Bonus 5: fork a conversation with a deep copy
#include <iostream>
#include <string>

class Conversation {
public:
    Conversation() : msgs_(new std::string[8]), count_(0) {}
    ~Conversation() { delete[] msgs_; }
    Conversation(const Conversation& other)       // deep copy: its own array
        : msgs_(new std::string[8]), count_(other.count_) {
        for (int i = 0; i < count_; i++) msgs_[i] = other.msgs_[i];
    }
    void add(const std::string& text) {
        if (count_ < 8) msgs_[count_++] = text;
    }
    void print(const std::string& label) const {
        std::cout << label;
        for (int i = 0; i < count_; i++) std::cout << (i == 0 ? " " : " | ") << msgs_[i];
        std::cout << "\n";
    }
private:
    std::string* msgs_;
    int count_;
};

int main() {
    Conversation base;
    base.add("system: Be brief.");
    base.add("user: Name a fruit.");
    Conversation a = base;
    Conversation b = base;
    a.add("assistant: Apple.");
    b.add("assistant: Mango.");
    base.print("base:");
    a.print("a:   ");
    b.print("b:   ");
    return 0;
}
