// Bonus 18: a training loop notifies listeners through weak_ptr,
// so a closed listener is skipped and never kept alive
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

class Listener {
public:
    virtual ~Listener() = default;
    virtual void on_epoch(int epoch, double loss) = 0;
};

class Logger : public Listener {
public:
    void on_epoch(int epoch, double loss) override {
        std::cout << "log: epoch " << epoch << " loss " << loss << "\n";
    }
};

class Best : public Listener {
public:
    ~Best() override { std::cout << "best loss: " << best_ << "\n"; }
    void on_epoch(int, double loss) override {
        if (loss < best_) best_ = loss;
    }
private:
    double best_ = 1e9;
};

class TrainingLoop {
public:
    void subscribe(const std::shared_ptr<Listener>& l) { listeners_.push_back(l); }
    void epoch(int e, double loss) {
        for (std::size_t k = 0; k < listeners_.size();) {
            if (std::shared_ptr<Listener> l = listeners_[k].lock()) {
                l->on_epoch(e, loss);
                k++;
            } else {
                listeners_.erase(listeners_.begin() + k);  // gone: forget it
            }
        }
    }
    std::size_t size() const { return listeners_.size(); }
private:
    std::vector<std::weak_ptr<Listener>> listeners_;
};

int main() {
    std::shared_ptr<Listener> logger = std::make_shared<Logger>();
    std::shared_ptr<Listener> best = std::make_shared<Best>();
    TrainingLoop loop;
    loop.subscribe(logger);
    loop.subscribe(best);
    std::vector<double> losses = {0.90, 0.55, 0.42, 0.40};  // a practice run
    for (std::size_t i = 0; i < losses.size(); i++) {
        loop.epoch(static_cast<int>(i) + 1, losses[i]);
        if (i == 1) {
            logger.reset();  // the app closes the logger after epoch 2
            std::cout << "logger closed\n";
        }
    }
    std::cout << "listeners left: " << loop.size() << "\n";
}
