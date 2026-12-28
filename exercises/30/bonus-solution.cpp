// Bonus 30: how many epochs until the loss is small enough?
#include <iostream>

int epochs_until(double x, double y, double lr, double target_loss) {
    double w = 0.0;
    for (int epoch = 0; epoch <= 100000; ++epoch) {
        double loss = (w * x - y) * (w * x - y);
        if (loss < target_loss) return epoch;
        if (loss != loss || loss > 1e300) return -1;   // not a number, or blown up: stop early
        w -= lr * 2.0 * (w * x - y) * x;
    }
    return -1;
}

int main() {
    std::cout << "lr 0.05: " << epochs_until(2, 6, 0.05, 0.001) << " epochs\n";
    std::cout << "lr 0.3:  " << epochs_until(2, 6, 0.3, 0.001) << " epochs\n";
}
