# Exercise 2 hints

1. A delegating constructor calls another constructor of the same class after a colon:
   `ChatSession() : ChatSession("tiny", 100) {}`. The body can stay empty.
2. An initialiser list comes after the closing bracket of the parameters: `: model(m), budget(b)`, in the order the
   members are declared. Then, in the body, `if (budget < 0) budget = 0;`.
3. The `initializer_list` constructor delegates too, `: ChatSession()`, and its body loops:
   `for (const std::string& t : opening) messages.push_back(t);`. The destructor's body is one line:
   `sessions_closed++;`.
