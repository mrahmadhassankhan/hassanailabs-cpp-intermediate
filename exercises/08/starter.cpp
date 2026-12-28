// Exercise 8: tokenizers behind one interface.
//   Tokenizer      an interface: name() and split(text), both pure virtual
//   WordTokenizer  splits on spaces: "what is C++" -> [what][is][C++]
//   CharTokenizer  one token per character, skipping spaces
//   count_tokens(t, text)  how many tokens t makes of text
//   cheapest(list, text)   the name() of the tokenizer that makes the
//                          fewest tokens (on a tie, the first one)
// Then run:  python3 check.py
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class Tokenizer {
public:
    virtual ~Tokenizer() = default;  // TODO 1: make the next two pure (= 0)
    virtual std::string name() const { return "?"; }
    virtual std::vector<std::string> split(const std::string&) const { return {}; }
};

class WordTokenizer : public Tokenizer {
public:
    std::string name() const override { return "words"; }
    std::vector<std::string> split(const std::string& text) const override {
        std::vector<std::string> tokens;
        // TODO 2: read every word of text into tokens, with
        //         std::istringstream in(text); (like cin, from a string)
        return tokens;
    }
};

class CharTokenizer : public Tokenizer {
public:
    std::string name() const override { return "chars"; }
    std::vector<std::string> split(const std::string& text) const override {
        std::vector<std::string> tokens;
        // TODO 3: push std::string(1, c) for every character c
        //         of text that is not a space
        return tokens;
    }
};

int count_tokens(const Tokenizer& t, const std::string& text) {
    return 0;  // TODO 4: how many tokens does t.split(text) make?
}

// the name() of the tokenizer with the fewest tokens (a tie keeps the first)
std::string cheapest(const std::vector<const Tokenizer*>& list,
                     const std::string& text) {
    std::string best;
    int fewest = -1;  // no count yet
    // TODO 5: for every tokenizer t in list, n = count_tokens(*t, text);
    //         when fewest < 0 or n < fewest, keep n in fewest
    //         and t->name() in best
    //         (the first tokenizer always becomes best)
    return best;
}

int main() {
    WordTokenizer words;
    CharTokenizer chars;
    std::string text = "what is C++";
    std::cout << words.name() << ": " << count_tokens(words, text) << "\n";
    std::cout << chars.name() << ": " << count_tokens(chars, text) << "\n";
    std::cout << "cheapest: " << cheapest({&words, &chars}, text) << "\n";
    return 0;
}
