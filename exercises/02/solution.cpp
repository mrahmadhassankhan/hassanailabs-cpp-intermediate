// Exercise 2: the constructors and the destructor of a chat session.
//   ChatSession s;                 model "tiny", budget 100 (delegate!)
//   ChatSession s("big", 500);     an initialiser list; a negative budget
//                                  becomes 0
//   ChatSession s{"Hi", "Hello"};  the default session, plus these opening
//                                  messages (a std::initializer_list)
//   ~ChatSession()                 adds 1 to sessions_closed
// The getters are written for you.
// Then run:  python3 check.py
#include <initializer_list>
#include <iostream>
#include <string>
#include <vector>

// counts every ChatSession whose destructor has run
int sessions_closed = 0;

class ChatSession {
private:
    std::string model;
    int budget = 0;                      // tokens this session may use
    std::vector<std::string> messages;

public:
    std::string get_model() { return model; }
    int get_budget() { return budget; }
    int size() { return static_cast<int>(messages.size()); }

    // the constructors and the destructor:
    ChatSession() : ChatSession("tiny", 100) {}

    ChatSession(const std::string& m, int b)
        : model(m), budget(b) {
        if (budget < 0) budget = 0;
    }

    ChatSession(std::initializer_list<std::string> opening)
        : ChatSession() {
        for (const std::string& t : opening) messages.push_back(t);
    }

    ~ChatSession() {
        sessions_closed++;
    }
};

int main() {
    {
        ChatSession quick;
        ChatSession big("big", 500);
        ChatSession hello{"You are a tutor.", "Hi!"};
        std::cout << quick.get_model() << " " << quick.get_budget() << ", "
                  << big.get_model() << " " << big.get_budget() << ", "
                  << hello.size() << " opening messages\n";
    }
    std::cout << "sessions closed: " << sessions_closed << "\n";
    return 0;
}
