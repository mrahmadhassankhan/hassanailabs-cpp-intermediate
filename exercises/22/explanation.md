# Exercise 22 explained

A binary file is just bytes copied from memory. `write` takes a pointer to the first byte and a number of bytes. A
`uint32_t` is exactly 4 bytes everywhere, which is why the exercise uses `std::uint32_t` and `std::int32_t` instead of
`int`: the file layout must not change with the compiler. `reinterpret_cast<const char*>` does not change any byte, it
only tells the compiler "treat this memory as characters", which is what `write` and `read` want.

The layout is a **header** (the count) followed by the data. The header lets `read_ints` know how many numbers to expect
without any separator between them, and it lets the reader notice a damaged file: if the stream ends early, `read`
fails, and the stream is false. `read_ints` reads into a temporary vector first, so a short file never leaves the
caller's vector half filled, the same strong guarantee as lesson 20.

`get_at` shows why binary files are fast to search: every number has the same size, so number `i` is at the byte
`4 + i * 4`. `seekg` jumps there directly, without reading the numbers before it. A text file cannot do this, because
`7` and `1000` take a different number of characters.

**Another way:** `std::vector<std::int32_t> v(count); in.read(...)` straight into `v` also works. The temporary is only
there to keep `v` safe when the file is short.
