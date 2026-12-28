# Exercise 22 hints

1. `write_ints`: first `std::uint32_t count = static_cast<std::uint32_t>(v.size());`. Then
   `out.write(reinterpret_cast<const char*>(&count), sizeof count);` writes the 4 bytes of `count`. The numbers are
   already in one block of memory, `v.data()`, so a second `out.write` with `v.size() * sizeof(std::int32_t)` bytes
   writes them all at once.
2. `read_ints`: `in.read(...)` returns the stream, and a stream is false when the read failed, so
   `if (!in.read(...)) return false;` works. Make `std::vector<std::int32_t> temp(count);` and read into
   `temp.data()`. Only when both reads worked, `v = std::move(temp);`, so a short file leaves `v` untouched.
3. `get_at`: `in.seekg(0);` first, because the stream may be anywhere. Read the count. If `i >= count`, throw. The number
   `i` starts at byte `sizeof count + i * sizeof(std::int32_t)`, so `in.seekg(that);` and read one `std::int32_t`.
