// Exercise 16: the rule of zero, and a class that must never be copied.
// TokenBuffer keeps the token ids of a prompt. It owns a raw block and has
// a destructor, but no copy functions: a copy shares the block, and the
// two destructors free it twice.
//   TODO 1  keep the ids in a std::vector<int> (no raw pointer, no size_)
//   TODO 2  remove the destructor: the vector frees the ids itself
//   TODO 3  ModelHandle must never be copied: = delete both copy functions
// Then run:  python3 check.py
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int loaded = 0;   // practice models loaded and not yet unloaded

class TokenBuffer {
public:
    explicit TokenBuffer(int n)
        : ids_(new int[n]{}), size_(n) {}        // TODO 1: ids_(n, 0)
    ~TokenBuffer() { delete[] ids_; }            // TODO 2: remove this line
    int& at(int i) { return ids_[i]; }
    int size() const { return size_; }           // TODO 1: the vector's size
private:
    int* ids_;                                   // TODO 1: a std::vector<int>
    int size_;                                   // TODO 1: remove this line
};

class ModelHandle {                              // a loaded practice model
public:
    explicit ModelHandle(std::string name) : name_(std::move(name)) { loaded++; }
    ~ModelHandle() { loaded--; }                 // unloads the model
    // TODO 3: delete the copy constructor
    // TODO 3: delete the copy assignment operator
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

int main() {
    TokenBuffer prompt(3);
    prompt.at(0) = 101;
    prompt.at(1) = 7592;
    prompt.at(2) = 102;
    TokenBuffer copy = prompt;
    copy.at(1) = 2088;
    std::cout << "prompt: " << prompt.at(1) << ", copy: " << copy.at(1) << "\n";
    ModelHandle model("tiny-chat");
    const ModelHandle& same = model;             // a reference, not a copy
    std::cout << same.name() << " loaded, models loaded: " << loaded << "\n";
    return 0;
}
