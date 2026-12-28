# Exercise 21 explained

A message must become text to go into a file, and come back as the same message. That is **serialisation**. The two
operators are the two directions, and they must agree on the format: here `role|text`, one message per line.

`operator<<` takes the stream by reference and returns the same stream. Returning it is what lets you chain
`file << m1 << "\n" << m2`. It writes only the message, no newline: the caller decides what comes after.

`operator>>` reads one whole line with `getline`, so the text may contain spaces and even more `|` characters. It
splits at the **first** bar with `find`. A line with no bar, or with an empty role, cannot be a message, so the
operator sets `failbit`. That is how every stream says "this read failed": `if (file >> m)` is false afterwards, and the
caller can count or report the bad line. Notice that `m` is only changed for a good line.

`read_all` puts each line into its own `istringstream`, a stream that reads from a string, and reuses `operator>>`
on it. The good messages go into the vector, and the failures are counted in `skipped`. An empty line fails too, because
`getline` finds nothing to read in an empty string.

**Another way:** `operator>>` could split on the bar with `std::getline(ss, role, '|')` and then read the rest of the
line. It works, but then a line without a bar must be detected a different way, and `find` makes the rule easy to see.
