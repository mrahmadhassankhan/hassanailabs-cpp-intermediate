// Bonus 25: six requests with std::async, one of them fails
#include <future>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::string answer(int id) {
    if (id == 4) throw std::runtime_error("bad request 4");
    return "answer " + std::to_string(id);
}

int main() {
    std::vector<std::future<std::string>> futures;
    for (int id = 1; id <= 6; ++id) futures.push_back(std::async(std::launch::async, answer, id));
    for (int id = 1; id <= 6; ++id) {
        try {
            std::cout << futures[static_cast<std::size_t>(id - 1)].get() << "\n";
        } catch (const std::exception& e) {
            std::cout << "request " << id << " failed: " << e.what() << "\n";
        }
    }
}
