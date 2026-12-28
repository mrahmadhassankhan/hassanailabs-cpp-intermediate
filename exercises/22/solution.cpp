// Exercise 22: a list of ints saved as bytes: a count, then the numbers.
//   Layout:  4 bytes = how many numbers (uint32), then 4 bytes per number.
//   TODO 1: write_ints writes the count, then all the numbers, as raw bytes
//   TODO 2: read_ints reads the count, then the numbers; false when the
//           stream has fewer numbers than the count says
//   TODO 3: get_at jumps straight to number i with seekg and reads only it;
//           throws std::out_of_range when i is not below the count
// Then run:  python3 check.py
#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

void write_ints(std::ostream& out, const std::vector<std::int32_t>& v) {
    std::uint32_t count = static_cast<std::uint32_t>(v.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof count);
    out.write(reinterpret_cast<const char*>(v.data()), static_cast<std::streamsize>(v.size() * sizeof(std::int32_t)));
}

bool read_ints(std::istream& in, std::vector<std::int32_t>& v) {
    std::uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof count)) return false;
    std::vector<std::int32_t> temp(count);
    if (!in.read(reinterpret_cast<char*>(temp.data()), static_cast<std::streamsize>(count * sizeof(std::int32_t)))) return false;
    v = std::move(temp);
    return true;
}

std::int32_t get_at(std::istream& in, std::uint32_t i) {
    std::uint32_t count = 0;
    in.seekg(0);
    in.read(reinterpret_cast<char*>(&count), sizeof count);
    if (i >= count) throw std::out_of_range("index past the end");
    in.seekg(static_cast<std::streamoff>(sizeof count + i * sizeof(std::int32_t)));
    std::int32_t x = 0;
    in.read(reinterpret_cast<char*>(&x), sizeof x);
    return x;
}

int main() {
    std::stringstream file(std::ios::in | std::ios::out | std::ios::binary);
    write_ints(file, {7, 8, 9});
    std::cout << "bytes written: " << file.str().size() << "\n";
    std::cout << "number 1 is " << get_at(file, 1) << "\n";
    file.seekg(0);
    std::vector<std::int32_t> back;
    std::cout << "read back: " << read_ints(file, back) << ", " << back.size() << " numbers\n";
}
