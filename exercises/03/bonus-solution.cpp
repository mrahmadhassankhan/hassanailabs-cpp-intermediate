// Bonus 3: a Batch of prompts with an array member, a const name and chaining
#include <iostream>
#include <string>

class Batch {
public:
    Batch(const std::string& n) : name(n) {}
    Batch& add(const std::string& p) {
        if (used < 3) prompts[used++] = p;
        else dropped++;
        return *this;
    }
    int size() const { return used; }
    int words() const {
        int w = 0;
        for (int i = 0; i < used; i++) {
            w++;
            for (char ch : prompts[i])
                if (ch == ' ') w++;
        }
        return w;
    }
    void print() const {
        std::cout << name << ": " << size() << " prompts, " << words() << " words, "
                  << dropped << " dropped\n";
        for (int i = 0; i < used; i++) std::cout << "  - " << prompts[i] << "\n";
    }
private:
    const std::string name;
    std::string prompts[3];
    int used = 0;
    int dropped = 0;
};

int main() {
    Batch jobs[2] = {Batch("morning"), Batch("evening")};
    jobs[0].add("Summarise this email").add("Translate hello").add("Write a haiku").add("One more");
    jobs[1].add("Explain pointers simply");
    for (const Batch& b : jobs) b.print();
}
