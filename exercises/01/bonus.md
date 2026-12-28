# Bonus exercise 1: which model fits on the laptop?

A model's memory is roughly its number of parameters times the bytes per weight. Write `cards.cpp` with a class
`ModelCard`:

- private: `name`, `billions` (parameters, in billions) and `bytes_per_weight`
- `bool set(const std::string& name, double billions, double bytes_per_weight)` refuses an empty name, a size of 0 or
  less, and bytes per weight other than 0.5, 1, 2 or 4 (it returns false and changes nothing)
- `double memory_gb()` and `std::string get_name()`, both defined OUTSIDE the class with `ModelCard::`

Then write a free function `ModelCard* largest_that_fits(ModelCard* cards, int n, double limit_gb)` that returns a
pointer to the card with the most memory that still fits in `limit_gb`, or `nullptr` when none fits.

Use these four cards and a limit of 8 GB (1 GB = 1 billion bytes here). It prints exactly:

```
tiny-1b: 2 GB
small-7b: 3.5 GB
medium-13b: 26 GB
big-70b: 35 GB
set(-3 billion): refused
largest that fits in 8 GB: small-7b
largest that fits in 1 GB: none
```

The cards are `tiny-1b` (1 billion, 2 bytes), `small-7b` (7 billion, 0.5 bytes), `medium-13b` (13 billion, 2 bytes)
and `big-70b` (70 billion, 0.5 bytes). A solution is in `bonus-solution.cpp`.
