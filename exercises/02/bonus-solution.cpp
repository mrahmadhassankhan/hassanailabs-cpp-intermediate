// Bonus exercise 2: settings checked in one constructor, and a log whose destructor reports
#include <iostream>
#include <stdexcept>
#include <string>

class GenerationSettings {
public:
    GenerationSettings(double t, int k, int max)
        : temperature(t), top_k(k), max_tokens(max) {
        if (temperature < 0 || temperature > 2)
            throw std::invalid_argument("temperature must be 0 to 2");
        if (top_k < 1) throw std::invalid_argument("top_k must be at least 1");
        if (max_tokens < 1) throw std::invalid_argument("max_tokens must be at least 1");
    }
    GenerationSettings() : GenerationSettings(0.7, 40, 256) {}
    explicit GenerationSettings(int max) : GenerationSettings(0.7, 40, max) {}
    std::string describe() {
        std::string t = std::to_string(temperature);
        t = t.substr(0, t.find_last_not_of('0') + 1);   // 0.700000 -> 0.7
        return "temperature " + t + ", top_k " + std::to_string(top_k) +
               ", max_tokens " + std::to_string(max_tokens);
    }
private:
    double temperature;
    int top_k;
    int max_tokens;
};

class RequestLog {
public:
    explicit RequestLog(const std::string& n) : name(n) { std::cout << "start: " << name << "\n"; }
    ~RequestLog() { std::cout << "done:  " << name << "\n"; }
private:
    std::string name;
};

int main() {
    {
        RequestLog log("default");
        GenerationSettings s;
        std::cout << "  " << s.describe() << "\n";
    }
    {
        RequestLog log("short answer");
        GenerationSettings s(32);
        std::cout << "  " << s.describe() << "\n";
    }
    try {
        RequestLog log("too hot");
        GenerationSettings s(3.5, 40, 256);
        std::cout << "  " << s.describe() << "\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "refused: " << e.what() << "\n";
    }
    return 0;
}
