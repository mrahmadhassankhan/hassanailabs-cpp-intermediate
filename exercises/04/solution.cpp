// Exercise 4: an RAII token reservation. Many model calls share one
// token budget. A Reservation takes its tokens from the Budget when it
// is made, and gives the unused ones back when it is destroyed, even
// when a model call throws.
//   TODO 1: the constructor takes reserved_ tokens from the budget
//   TODO 2: the destructor gives back reserved_ - used_
//   TODO 3: a Reservation cannot be copied
//   TODO 4: use(n) refuses to use more tokens than were reserved
// Then run:  python3 check.py
#include <iostream>
#include <stdexcept>

class Budget {  // given: no need to change it
public:
    explicit Budget(int tokens) : left_(tokens) {}
    void take(int n) {
        if (n > left_) throw std::runtime_error("over budget");
        left_ -= n;
    }
    void give_back(int n) { left_ += n; }
    int left() const { return left_; }
private:
    int left_;
};

class Reservation {
public:
    Reservation(Budget& budget, int reserved) : budget_(budget), reserved_(reserved) {
        budget_.take(reserved_);  // throws "over budget": no object, nothing taken
    }
    ~Reservation() {
        budget_.give_back(reserved_ - used_);
    }
    Reservation(const Reservation&) = delete;
    Reservation& operator=(const Reservation&) = delete;
    void use(int n) {
        if (used_ + n > reserved_)
            throw std::logic_error("used more than reserved");
        used_ += n;
    }
    int used() const { return used_; }
private:
    Budget& budget_;
    int reserved_;
    int used_ = 0;
};

int main() {
    Budget budget(100);
    try {
        Reservation r(budget, 30);
        r.use(12);
        throw std::runtime_error("the model call failed");
    } catch (const std::exception& e) {
        std::cout << "error: " << e.what() << "\n";
    }
    std::cout << "tokens left: " << budget.left() << "\n";
}
