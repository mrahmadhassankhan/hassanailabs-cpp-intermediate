// Exercise 23: add up a big vector with several threads.
//   chunk(n, parts, i) gives the range [begin, end) of items for part i,
//   so that the parts cover 0..n with no gaps and no overlap.
//   TODO 1: chunk: begin = i * n / parts, end = (i + 1) * n / parts
//   TODO 2: pick_threads(wanted, hardware): at most `hardware` threads (a
//           hardware value of 0 means unknown, so use 1), at least 1
//   TODO 3: parallel_sum: one std::thread per part. Each thread adds its
//           chunk into its OWN slot of partial, so no two threads write the
//           same variable. Join them all, then add up the partial sums.
// Then run:  python3 check.py
#include <algorithm>
#include <iostream>
#include <numeric>
#include <thread>
#include <utility>
#include <vector>

std::pair<std::size_t, std::size_t> chunk(std::size_t n, std::size_t parts, std::size_t i) {
    // TODO 1: begin = i * n / parts, end = (i + 1) * n / parts
    (void)n;
    (void)parts;
    (void)i;
    return {0, 0};
}

unsigned pick_threads(unsigned wanted, unsigned hardware) {
    // TODO 2: at most `hardware` threads (0 means unknown: use 1), and at least 1
    (void)hardware;
    return wanted;
}

long long parallel_sum(const std::vector<int>& v, unsigned parts) {
    // TODO 3: one thread per part. Each thread sums its chunk into partial[p].
    //         Join every thread, then add up partial.
    (void)v;
    (void)parts;
    return 0;
}

int main() {
    std::vector<int> v(1000);
    std::iota(v.begin(), v.end(), 1);
    unsigned parts = pick_threads(4, std::thread::hardware_concurrency());
    std::cout << "sum 1..1000 with " << parts << " threads: " << parallel_sum(v, parts) << "\n";
}
