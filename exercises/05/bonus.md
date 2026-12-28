# Bonus exercise 5: fork a conversation

Chat apps let you go back to a message and try a different question: the conversation forks into two branches that
share their start. Write `fork.cpp` with a `Conversation` class that keeps up to 8 messages in a heap array it owns:

```cpp
class Conversation {
public:
    Conversation() : msgs_(new std::string[8]), count_(0) {}
    ~Conversation() { delete[] msgs_; }
    // write: a deep copy constructor, add(text) and print(label)
private:
    std::string* msgs_;
    int count_;
};
```

- The copy constructor gets its own `new std::string[8]` and copies the `count_` messages (a deep copy).
- `add(text)` puts a message at the end (ignore it when 8 are already there).
- `print(label)` prints the label, then the messages separated by ` | `.

In `main`, add "system: Be brief." and "user: Name a fruit." to `base`, copy it into `a` and `b`, add
"assistant: Apple." to `a` and "assistant: Mango." to `b`, then print all three. It prints exactly:

```
base: system: Be brief. | user: Name a fruit.
a:    system: Be brief. | user: Name a fruit. | assistant: Apple.
b:    system: Be brief. | user: Name a fruit. | assistant: Mango.
```

With the compiler's shallow copy, all three would share one array, the branches would overwrite each other, and the
program would end with a double free. A solution is in `bonus-solution.cpp`.
