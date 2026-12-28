// Exercise 1: a usage meter counts the tokens a chat app sends to the model
// (in) and gets back (out). Complete the four TODOs:
//   record(in, out)  one call: add its tokens and count the call
//   total()          all tokens, in and out
//   average()        tokens per call, as a double (0 when there are no calls)
//   busiest(a, b)    a pointer to the meter with the larger total (a on a tie)
// Then run:  python3 check.py
#include <iostream>

class UsageMeter {
public:
    void record(int tokens_in, int tokens_out);
    int total();
    double average();
    int calls() { return n_calls; }
private:
    int n_calls = 0;
    int in = 0;      // tokens sent to the model
    int out = 0;     // tokens the model sent back
};

void UsageMeter::record(int tokens_in, int tokens_out) {
    n_calls++;
    in += tokens_in;
    out += tokens_out;
}

int UsageMeter::total() {
    return in + out;
}

double UsageMeter::average() {
    if (n_calls == 0) return 0;
    return static_cast<double>(total()) / n_calls;
}

UsageMeter* busiest(UsageMeter* a, UsageMeter* b) {
    if (b->total() > a->total()) return b;
    return a;
}

int main() {
    UsageMeter tutor, coder;
    tutor.record(120, 80);
    tutor.record(40, 60);
    coder.record(300, 500);
    std::cout << "tutor: " << tutor.total() << " tokens in "
              << tutor.calls() << " calls, " << tutor.average() << " per call\n";
    std::cout << "busiest: " << busiest(&tutor, &coder)->total() << " tokens\n";
    return 0;
}
