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
    // TODO 1: write the count as a std::uint32_t, then the numbers (out.write)
    (void)out;
    (void)v;
}

bool read_ints(std::istream& in, std::vector<std::int32_t>& v) {
    // TODO 2: read the count, then count numbers; return false if a read fails
    (void)in;
    (void)v;
    return false;
}

std::int32_t get_at(std::istream& in, std::uint32_t i) {
    // TODO 3: read the count; throw std::out_of_range if i >= count;
    //         in.seekg(4 + i * 4) and read one number
    (void)in;
    (void)i;
    return 0;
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
