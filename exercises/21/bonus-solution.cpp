// Bonus 21: a vocabulary saved to and loaded from CSV text
#include <iostream>
#include <map>
#include <sstream>
#include <string>

void save(const std::map<std::string, int>& vocab, std::ostream& out) {
    for (const auto& [word, id] : vocab) out << word << ',' << id << "\n";
}

int load(std::istream& in, std::map<std::string, int>& vocab) {
    std::string line;
    int line_no = 0, loaded = 0;
    while (std::getline(in, line)) {
        ++line_no;
        std::stringstream ss(line);
        std::string word, id;
        bool ok = std::getline(ss, word, ',') && std::getline(ss, id, ',');
        int value = 0;
        if (ok) {
            try {
                std::size_t used = 0;
                value = std::stoi(id, &used);
                ok = used == id.size();
            } catch (const std::exception&) {
                ok = false;
            }
        }
        if (!ok) {
            std::cout << "line " << line_no << " skipped: " << line << "\n";
            continue;
        }
        vocab[word] = value;
        ++loaded;
    }
    return loaded;
}

int main() {
    std::map<std::string, int> vocab = {{"hello", 1}, {"world", 2}, {"cat", 3}};
    std::stringstream file;
    save(vocab, file);
    std::cout << file.str();

    std::map<std::string, int> again;
    std::istringstream text("hello,1\nworld,two\ncat,3\nfish\n");
    int n = load(text, again);
    std::cout << "loaded " << n << " words:";
    for (const auto& [word, id] : again) std::cout << ' ' << word << '=' << id;
    std::cout << "\n";
}
