// Bonus 20: a model's scores, read with errors as values
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

struct Score {
    std::string label;
    double value;
};

enum class LineError { ok, empty, no_space, bad_number };
const char* names[] = {"ok", "empty", "no_space", "bad_number"};

LineError parse_line(const std::string& line, Score& out) {
    if (line.empty()) return LineError::empty;
    std::size_t space = line.find(' ');
    if (space == std::string::npos) return LineError::no_space;
    std::string number = line.substr(space + 1);
    double v = 0;
    try {
        std::size_t used = 0;
        v = std::stod(number, &used);
        if (used != number.size()) return LineError::bad_number;
    } catch (const std::exception&) {  // invalid_argument or out_of_range
        return LineError::bad_number;
    }
    out = Score{line.substr(0, space), v};
    return LineError::ok;
}

std::optional<Score> try_parse(const std::string& line) {
    Score s;
    if (parse_line(line, s) != LineError::ok) return std::nullopt;
    return s;
}

int main() {
    const std::vector<std::string> lines = {"cat 0.91", "", "dog", "bird high", "fish 0.12"};
    int good = 0;
    for (std::size_t i = 0; i < lines.size(); i++) {
        Score s;
        LineError err = parse_line(lines[i], s);
        if (err == LineError::ok) {
            std::cout << s.label << " " << s.value << "\n";
            good++;
        } else {
            std::cout << "line " << i + 1 << " skipped: " << names[static_cast<int>(err)] << "\n";
        }
    }
    std::cout << "good lines: " << good << " of " << lines.size() << "\n";
    std::optional<Score> best;
    for (const std::string& line : lines) {
        std::optional<Score> s = try_parse(line);
        if (s && (!best || s->value > best->value)) best = s;
    }
    Score none{"none", 0};
    Score b = best.value_or(none);
    std::cout << "best: " << b.label;
    if (best) std::cout << " " << b.value;
    std::cout << "\n";
}
