# Exercise 4 hints

1. The constructor's body runs after the members are set, so `budget_.take(reserved_);` is all TODO 1 needs. If
   `take` throws "over budget", the constructor never finishes: there is no object, so no destructor runs and nothing
   is given back (nothing was taken).
2. The destructor gives back what was reserved but not used: `budget_.give_back(reserved_ - used_);`. Destructors
   run at the closing brace and also while an exception unwinds the stack, so the tokens always come back.
3. Delete both copy operations, with `= delete` from lesson 2: `Reservation(const Reservation&) = delete;` and
   `Reservation& operator=(const Reservation&) = delete;`. In `use`, check before you change anything:
   `if (used_ + n > reserved_) throw std::logic_error("used more than reserved");`, and only then `used_ += n;`.
