// Bonus 24: a thread-safe log
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class Log {
public:
    void add(const std::string& line) {
        std::lock_guard<std::mutex> lock(m_);
        lines_.push_back(line);
    }
    std::vector<std::string> lines() const {
        std::lock_guard<std::mutex> lock(m_);
        return lines_;
    }

private:
    mutable std::mutex m_;
    std::vector<std::string> lines_;
};

int main() {
    Log log;
    {
        std::vector<std::jthread> pool;
        for (int t = 0; t < 4; ++t)
            pool.emplace_back([&log, t] {
                for (int i = 0; i < 1000; ++i) log.add("thread " + std::to_string(t) + " line " + std::to_string(i));
            });
    }
    std::vector<std::string> all = log.lines();
    std::cout << all.size() << " lines\n";

    bool ordered = true;
    for (int t = 0; t < 4; ++t) {
        int next = 0;
        std::string prefix = "thread " + std::to_string(t) + " line ";
        for (const std::string& line : all) {
            if (line.rfind(prefix, 0) != 0) continue;
            if (line != prefix + std::to_string(next)) ordered = false;
            ++next;
        }
    }
    std::cout << "every thread's lines are in order: " << std::boolalpha << ordered << "\n";
}
