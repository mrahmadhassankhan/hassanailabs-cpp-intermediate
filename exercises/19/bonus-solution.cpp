// Bonus 19: an agent's tool runner with its own exception classes
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class UnknownTool : public std::runtime_error {
public:
    explicit UnknownTool(const std::string& name) : std::runtime_error("unknown tool: " + name) {}
};

class MathError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

int run_tool(const std::string& name, int a, int b) {
    if (name == "add") return a + b;
    if (name == "mul") return a * b;
    if (name == "div") {
        if (b == 0) throw MathError("cannot divide by 0");
        return a / b;
    }
    throw UnknownTool(name);
}

int logged_run(const std::string& name, int a, int b) {
    try {
        return run_tool(name, a, b);
    } catch (const std::exception& e) {
        std::cout << "log: " << e.what() << "\n";
        throw;  // the same object: a MathError stays a MathError
    }
}

struct Call {
    std::string name;
    int a, b;
};

int main() {
    std::vector<Call> calls = {{"add", 2, 3}, {"div", 7, 0}, {"mul", 4, 5}, {"search", 1, 2}, {"add", 1, 1}};
    try {
        for (const Call& c : calls) {
            std::string text = c.name + " " + std::to_string(c.a) + " " + std::to_string(c.b);
            try {
                int r = logged_run(c.name, c.a, c.b);
                std::cout << text << " = " << r << "\n";
            } catch (const MathError&) {
                std::cout << text << " skipped\n";
            }
        }
    } catch (const UnknownTool& e) {
        std::cout << "stopped: " << e.what() << "\n";
    }
}
