# Exercise 18 explained

Ownership in this program goes one way. A `Conversation` owns its messages: its vector holds a `std::shared_ptr` to
each one, and the caller of `post` may keep another `shared_ptr` (the pinned message in `main`), so a message can have
two owners at once. That is why `m.use_count()` is 2 right after `post`.

The link from a message back to its conversation is a `std::weak_ptr`. It lets the message find its conversation, but
it does not keep it alive. If it were a `shared_ptr`, the conversation would own its messages and every message would
own the conversation: a reference cycle. When `main` drops its last `shared_ptr` to the conversation, the count would
fall from 3 to 2, never to 0, so nothing would be freed. The leak check shows exactly that: 1 conversation and 2
messages still alive.

`where()` turns the weak link into a real owner for a moment with `lock()`. While the conversation exists, `lock()`
returns a `shared_ptr` that owns it, so reading `title` is safe even if another part of the program lets go at the
same time. Once the conversation is gone, `lock()` returns an empty `shared_ptr`, and `where()` says `(closed)`.

`post` takes the conversation by `const std::shared_ptr<Conversation>&`: it does not need its own copy, because the
message only stores a `weak_ptr`.

**Another way:** `where()` can ask `conv_.expired()` first, then lock. But between the two calls another owner could
let go, so `lock()` alone is the safe habit: one call that answers and keeps the object alive while you use it.
