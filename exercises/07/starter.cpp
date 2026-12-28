// Exercise 7: practice models behind one Model pointer.
//   Model           the base: name(), reply(prompt) and a destructor, all virtual
//   EchoModel       replies "You said: " + prompt
//   WordCountModel  replies with the number of words, like "3 words"
//   ask_all(models, prompt)  joins every "name: reply" with " | "
// Then run:  python3 check.py
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// TODO 1: make name, reply and the destructor virtual
class Model {
public:
    std::string name() const { return "model"; }
    std::string reply(const std::string&) const { return "..."; }
    ~Model() = default;
};

class EchoModel : public Model {
public:
    // TODO 2: mark both functions override
    std::string name() const { return "echo"; }
    std::string reply(const std::string& p) const { return "You said: " + p; }
};

// WordCountModel is written for you, except one line (TODO 3).
class WordCountModel : public Model {
public:
    static inline int destroyed = 0;   // how many were destroyed

    std::string name() const override { return "words"; }
    std::string reply(const std::string& prompt) const override {
        std::istringstream in(prompt);   // reads the prompt word by word
        std::string word;
        int n = 0;
        // TODO 3: read with in >> word until it fails, adding 1 to n
        return std::to_string(n) + " words";
    }
    ~WordCountModel() override { destroyed++; }
};

// TODO 4: ask every model the same prompt
std::string ask_all(const std::vector<Model*>& models, const std::string& prompt) {
    std::string out;
    // for every model, add "name: reply" to out, with " | "
    // between two answers, for example:
    //   "echo: You said: hi | words: 1 words"
    (void)models; (void)prompt;   // remove this line
    return out;
}

int main() {
    EchoModel echo;
    WordCountModel words;
    std::vector<Model*> models{&echo, &words};
    std::cout << ask_all(models, "hello there") << "\n";
    Model* m = new WordCountModel();
    delete m;                          // must run ~WordCountModel
    std::cout << "destroyed: " << WordCountModel::destroyed << "\n";
    return 0;
}
