// Exercise 15: make ModelWeights movable.
//   The copy functions are done: they deep-copy the weights.
//   Write the move constructor and the move assignment: take
//   other's block, leave other empty, and mark both noexcept.
// Then run:  python3 check.py
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int copies = 0;       // deep copies made so far
int live_blocks = 0;  // weight blocks allocated and not yet freed

class ModelWeights {
public:
    ModelWeights(std::string name, std::size_t n)
        : name_(std::move(name)), size_(n), data_(new float[n]{}) {
        live_blocks++;
    }
    ~ModelWeights() { release(); }
    ModelWeights(const ModelWeights& o)                 // deep copy
        : name_(o.name_), size_(o.size_), data_(new float[o.size_]) {
        for (std::size_t i = 0; i < size_; i++) data_[i] = o.data_[i];
        live_blocks++;
        copies++;
    }
    ModelWeights(ModelWeights&& other)              // TODO 5: noexcept
        : name_(), size_(0),         // TODO 1: take other's name
          data_(nullptr) {           //   (std::move), size and block
        // TODO 2: then leave other empty:
        //         other.size_ = 0 and other.data_ = nullptr
    }

    ModelWeights& operator=(ModelWeights&& other) { // TODO 5: noexcept
        // TODO 3: if this == &other, return *this at once
        // TODO 4: release() your own old block,
        //         take other's data_ and size_,
        //         and its name_ with std::move,
        //         then leave other empty:
        //         data_ nullptr and size_ 0.
        // TODO 5: add noexcept to both move functions.
        return *this;
    }
    ModelWeights& operator=(const ModelWeights& o) {    // deep copy
        if (this == &o) return *this;
        float* fresh = new float[o.size_];
        for (std::size_t i = 0; i < o.size_; i++) fresh[i] = o.data_[i];
        release();
        data_ = fresh;
        size_ = o.size_;
        name_ = o.name_;
        live_blocks++;
        copies++;
        return *this;
    }

    void fill(float v) { for (std::size_t i = 0; i < size_; i++) data_[i] = v; }
    float at(std::size_t i) const { return i < size_ ? data_[i] : -1.0f; }
    std::size_t size() const { return size_; }
    const float* raw() const { return data_; }
    const std::string& name() const { return name_; }

private:
    void release() {                  // free our block, if we have one
        if (data_ != nullptr) live_blocks--;
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
    }
    std::string name_;
    std::size_t size_;
    float* data_;
};

int main() {
    std::vector<ModelWeights> zoo;
    for (int i = 0; i < 5; i++) zoo.push_back(ModelWeights("model-" + std::to_string(i), 1000));
    ModelWeights best("best", 10);
    best = std::move(zoo[4]);
    std::cout << "zoo holds " << zoo.size() << " models, best is " << best.name()
              << " with " << best.size() << " weights\n";
    std::cout << "copies: " << copies << ", live blocks: " << live_blocks << "\n";
    return 0;
}
