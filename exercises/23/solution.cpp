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
    return {i * n / parts, (i + 1) * n / parts};
}

unsigned pick_threads(unsigned wanted, unsigned hardware) {
    if (hardware == 0) hardware = 1;
    return std::max(1u, std::min(wanted, hardware));
}

long long parallel_sum(const std::vector<int>& v, unsigned parts) {
    std::vector<long long> partial(parts, 0);
    std::vector<std::thread> pool;
    for (unsigned p = 0; p < parts; ++p) {
        pool.emplace_back([&v, &partial, parts, p] {
            auto [begin, end] = chunk(v.size(), parts, p);
            partial[p] = std::accumulate(v.begin() + static_cast<std::ptrdiff_t>(begin), v.begin() + static_cast<std::ptrdiff_t>(end), 0LL);
        });
    }
    for (std::thread& t : pool) t.join();
    return std::accumulate(partial.begin(), partial.end(), 0LL);
}

int main() {
    std::vector<int> v(1000);
    std::iota(v.begin(), v.end(), 1);
    unsigned parts = pick_threads(4, std::thread::hardware_concurrency());
    std::cout << "sum 1..1000 with " << parts << " threads: " << parallel_sum(v, parts) << "\n";
}
