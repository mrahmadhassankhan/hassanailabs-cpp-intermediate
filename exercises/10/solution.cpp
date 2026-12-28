// Exercise 10: Window<T> keeps only the newest `capacity` items,
// like a chat app that sends the model only the last few messages.
//   push(x)      adds x; when the window is too full, drops the oldest
//   contains(x)  true when x is still in the window
//   size(), oldest(), newest() and dropped() are written for you
// Finish TODO 1 to 3, then run:  python3 check.py
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// Window<std::string> chat(2) keeps the last 2 messages; older ones
// are erased, and dropped() counts how many.

// Window<> means Window<int>: T has the default type int
template <typename T = int>
class Window {
public:
    explicit Window(std::size_t capacity) : capacity_(capacity) {}
    void push(const T& item);
    bool contains(const T& item) const;
    std::size_t size() const { return items_.size(); }
    const T& oldest() const { return items_.front(); }
    const T& newest() const { return items_.back(); }
    int dropped() const { return dropped_; }
private:
    std::vector<T> items_;
    std::size_t capacity_;
    int dropped_ = 0;
};

template <typename T>
void Window<T>::push(const T& item) {
    items_.push_back(item);
    if (items_.size() <= capacity_) return;  // still room
    items_.erase(items_.begin());            // drop the oldest
    dropped_++;
}

template <typename T>
bool Window<T>::contains(const T& item) const {
    for (const T& x : items_) if (x == item) return true;
    return false;
}

int main() {
    Window<std::string> chat(2);
    chat.push("hi");
    chat.push("how are you?");
    chat.push("fine");
    if (chat.size() > 0)
        std::cout << chat.oldest() << " | " << chat.newest() << "\n";
    std::cout << "dropped " << chat.dropped() << ", has hi: " << std::boolalpha
              << chat.contains("hi") << "\n";
}
