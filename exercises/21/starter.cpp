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
    // TODO 1: write role, then '|', then text
    (void)m;
    return os;
}

std::istream& operator>>(std::istream& is, Message& m) {
    // TODO 2: read a line; find '|'; fill m.role and m.text,
    //         or call is.setstate(std::ios::failbit) for a bad line
    (void)m;
    return is;
}

std::vector<Message> read_all(std::istream& in, int& skipped) {
    // TODO 3: for each line, try  ss >> m  on an istringstream; count the bad ones
    (void)in;
    skipped = 0;
    return {};
}

int main() {
    std::stringstream file;
    file << Message{"user", "hello"} << "\n" << Message{"assistant", "hi, how can I help?"} << "\n" << "oops\n";
    int skipped = 0;
    std::vector<Message> all = read_all(file, skipped);
    for (const Message& m : all) std::cout << m << "\n";
    std::cout << all.size() << " loaded, " << skipped << " skipped\n";
}
