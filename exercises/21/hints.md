# Exercise 21 hints

1. `operator<<`: `os` is the stream to write to. Write `m.role`, then the character `'|'`, then `m.text`, and
   `return os;` so that `os << a << b` can be chained. A one-line version: `return os << m.role << '|' << m.text;`.
2. `operator>>`: first `std::getline(is, line)`. If that fails there is no line left, so just `return is;`. Then
   `line.find('|')` gives the position of the first bar, or `std::string::npos` when there is none. For a bad line
   (`npos`, or position 0 because the role is empty) call `is.setstate(std::ios::failbit);` and return. Otherwise
   `substr(0, bar)` is the role and `substr(bar + 1)` is the text.
3. `read_all`: read each line with `std::getline(in, line)`, put it in an `std::istringstream ss(line);`, and try
   `ss >> m`. The stream is true when the read worked: push the message, else add one to `skipped`.
