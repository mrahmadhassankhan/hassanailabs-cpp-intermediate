// Exercise 21: chat messages that save and load themselves, one per line.
//   A saved message is one line:  role|text   (for example  user|hello)
//   TODO 1: operator<< writes a message as role|text (no newline)
//   TODO 2: operator>> reads one whole line. No '|' in it, or an empty role,
//           means a bad line: set failbit on the stream
//   TODO 3: read_all reads every line of a stream, keeps the good messages
//           and counts the bad lines in skipped
// Then run:  python3 check.py
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Message {
    std::string role;
    std::string text;
};

std::ostream& operator<<(std::ostream& os, const Message& m) {
    return os << m.role << '|' << m.text;
}

std::istream& operator>>(std::istream& is, Message& m) {
    std::string line;
    if (!std::getline(is, line)) return is;
    std::size_t bar = line.find('|');
    if (bar == std::string::npos || bar == 0) {
        is.setstate(std::ios::failbit);
        return is;
    }
    m.role = line.substr(0, bar);
    m.text = line.substr(bar + 1);
    return is;
}

std::vector<Message> read_all(std::istream& in, int& skipped) {
    std::vector<Message> result;
    skipped = 0;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        Message m;
        if (ss >> m) result.push_back(m);
        else ++skipped;
    }
    return result;
}

int main() {
    std::stringstream file;
    file << Message{"user", "hello"} << "\n" << Message{"assistant", "hi, how can I help?"} << "\n" << "oops\n";
    int skipped = 0;
    std::vector<Message> all = read_all(file, skipped);
    for (const Message& m : all) std::cout << m << "\n";
    std::cout << all.size() << " loaded, " << skipped << " skipped\n";
}
