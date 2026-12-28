# Exercise 18 hints

1. TODO 1 is one word: change the member to `std::weak_ptr<Conversation> conv_;`. A `weak_ptr` can be set from a
   `shared_ptr` with `=`, but it never adds an owner, so the Conversation and its Messages no longer own each other.
2. In `where()`, a `weak_ptr` has no arrow. Ask it for a `shared_ptr` first:
   `std::shared_ptr<Conversation> c = conv_.lock();`. If the conversation still exists, `c` owns it for a moment and
   `if (c) return c->title;` works. If it is gone, `c` is empty, and the function goes on to `return "(closed)";`.
3. In `post`, make the message with `std::shared_ptr<Message> m = std::make_shared<Message>(text);`, set the back link
   with `m->conv_ = conv;`, add it with `conv->messages.push_back(m);` (this copies the shared_ptr, so the vector
   becomes a second owner), and `return m;`.
