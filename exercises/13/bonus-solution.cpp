// Bonus 13: a tiny tool router with std::function and lambdas
#include <algorithm>
#include <cctype>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using Tool = std::function<std::string(const std::string&)>;

int main() {
    std::map<std::string, Tool> tools = {
        {"upper", [](const std::string& s) {
             std::string out = s;
             for (char& ch : out)
                 ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
             return out;
         }},
        {"words", [](const std::string& s) {
             return std::to_string(std::count(s.begin(), s.end(), ' ') + 1);
         }},
        {"reverse", [](const std::string& s) {
             std::string out = s;
             std::reverse(out.begin(), out.end());
             return out;
         }}};

    std::vector<std::string> calls = {"upper:refund approved", "words:the cat sat on the mat",
                                      "reverse:stressed", "weather:Paris"};
    for (const std::string& call : calls) {
        auto colon = call.find(':');
        std::string name = call.substr(0, colon);
        std::string input = call.substr(colon + 1);
        auto it = tools.find(name);
        if (it == tools.end())
            std::cout << "unknown tool: " << name << "\n";
        else
            std::cout << name << " -> " << it->second(input) << "\n";
    }
}
