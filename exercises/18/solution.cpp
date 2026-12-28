// Exercise 18: an AI chat app. A Conversation owns its Messages
// through shared_ptr, and each Message links back to its Conversation.
//   TODO 1: make the back link conv_ a std::weak_ptr, so the two
//           classes do not own each other (the check counts leaks)
//   TODO 2: where() returns the title of the message's conversation,
//           or "(closed)" when the conversation is gone: use lock()
//   TODO 3: post(conv, text) makes a Message with std::make_shared,
//           links it to conv, adds it to conv->messages, returns it
// alive counts the objects that exist, so the check sees leaks.
// Then run:  python3 check.py
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Conversation;

struct Message {
    inline static int alive = 0;  // how many messages exist now
    std::string text;
    std::weak_ptr<Conversation> conv_;
    explicit Message(std::string t) : text(std::move(t)) { alive++; }
    ~Message() { alive--; }
    std::string where() const;
};

struct Conversation {
    inline static int alive = 0;  // how many conversations exist now
    std::string title;
    std::vector<std::shared_ptr<Message>> messages;
    explicit Conversation(std::string t) : title(std::move(t)) { alive++; }
    ~Conversation() { alive--; }
};

std::string Message::where() const {
    std::shared_ptr<Conversation> c = conv_.lock();
    if (c) return c->title;
    return "(closed)";
}

std::shared_ptr<Message> post(const std::shared_ptr<Conversation>& conv,
                              const std::string& text) {
    std::shared_ptr<Message> m = std::make_shared<Message>(text);
    m->conv_ = conv;
    conv->messages.push_back(m);
    return m;
}

int main() {
    std::shared_ptr<Message> pinned;
    {
        auto conv = std::make_shared<Conversation>("trip plan");
        post(conv, "Find a cheap hotel");
        pinned = post(conv, "Book the train");
        std::cout << pinned->where() << ", owners: " << pinned.use_count() << "\n";
    }
    std::cout << pinned->where() << ", owners: " << pinned.use_count() << "\n";
    std::cout << "alive: " << Conversation::alive << " conversations, "
              << Message::alive << " message\n";
}
