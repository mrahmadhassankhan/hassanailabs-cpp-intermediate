// Bonus 22: floats saved with a magic number and a count
#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr std::uint32_t kMagic = 0x464C5431;

void save(std::ostream& out, const std::vector<float>& v) {
    std::uint32_t head[2] = {kMagic, static_cast<std::uint32_t>(v.size())};
    out.write(reinterpret_cast<const char*>(head), sizeof head);
    out.write(reinterpret_cast<const char*>(v.data()), static_cast<std::streamsize>(v.size() * sizeof(float)));
}

std::vector<float> load(std::istream& in) {
    std::uint32_t head[2] = {0, 0};
    if (!in.read(reinterpret_cast<char*>(head), sizeof head)) throw std::runtime_error("short file");
    if (head[0] != kMagic) throw std::runtime_error("bad magic");
    std::vector<float> v(head[1]);
    if (!in.read(reinterpret_cast<char*>(v.data()), static_cast<std::streamsize>(v.size() * sizeof(float))))
        throw std::runtime_error("short file");
    return v;
}

int main() {
    std::stringstream file(std::ios::in | std::ios::out | std::ios::binary);
    save(file, {1.5f, -2.0f, 0.25f});
    std::string text = file.str();
    std::cout << "bytes: " << text.size() << "\n";

    std::stringstream good(text, std::ios::in | std::ios::binary);
    std::cout << "loaded:";
    for (float x : load(good)) std::cout << ' ' << x;
    std::cout << "\n";

    std::string flipped = text;
    flipped[0] = 'X';
    std::string cut = text.substr(0, text.size() - 4);
    for (const std::string* t : {&flipped, &cut}) {
        std::stringstream in(*t, std::ios::in | std::ios::binary);
        try {
            load(in);
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
}
