# Exercise 6 explained

`a + b`, `u * 3` and `a < b` are only calls to functions named `operator+`, `operator*` and `operator<=>`. Usage gives
them a meaning for token counts.

`+=` is a member because it changes its left operand, this object, and returns `*this` by reference, just like `+=` on
an int. `+` is a non-member built on it: its first parameter `a` is taken BY VALUE, so it is already a copy; adding `b`
to the copy and returning it leaves the caller's `a` and `b` untouched. Writing `+=` first and `+` on top means the
adding logic lives in one place.

`u * n` and `n * u` are two friends. A member `operator*` could only handle `u * n`, because a member always has this
object on the left. The second one simply calls the first.

`operator<=>` compares the two totals with the built-in `<=>` on ints, which returns a `std::strong_ordering`. From it
the compiler rewrites `a < b` as `(a <=> b) < 0`, and the same for `>`, `<=` and `>=`, so `std::sort` (which uses `<`)
puts the cheapest request first. A hand-written `<=>` does not give `==`, so `operator==` is written too; `!=` then
comes free in C++20.

**Another way:** a member `Usage operator*(int n) const` handles `u * n`, and a non-member
`Usage operator*(int n, const Usage& u) { return u * n; }` handles `n * u` through the public interface, with no
friend at all.
