# Bonus exercise 4: all or nothing with a Transaction

A chat history must never keep half a batch of messages. Write `transaction.cpp` with an RAII class `Transaction`:

- its constructor takes a `std::vector<std::string>& history` and remembers `history.size()`;
- `commit()` marks the work as done;
- its destructor shrinks the history back to the remembered size (`history.resize(old_size)`) unless `commit()` was
  called. It must not be copied.

Then write `void add_batch(std::vector<std::string>& history, const std::vector<std::string>& batch)`: it makes a
`Transaction`, pushes the messages one by one, throws `std::invalid_argument("empty message")` for an empty one, and
calls `commit()` at the end. Start with `{"system: be brief"}`, add `{"user: hi", "assistant: hello"}`, then try
`{"user: one", "", "user: three"}`. It prints:

```
added 2, history has 3 messages
error: empty message, history has 3 messages
system: be brief
user: hi
assistant: hello
```

A solution is in `bonus-solution.cpp`.
