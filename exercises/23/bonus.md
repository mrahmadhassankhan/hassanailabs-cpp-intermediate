# Bonus exercise 23: count words in parallel

Write `parallel_words.cpp`. Take a `std::vector<std::string>` of at least 8 short texts (write them yourself). Count the
words of every text in parallel, with one `std::jthread` per chunk of texts, using 3 chunks. Every thread writes only
the slots of its own chunk in a `std::vector<std::size_t> counts`.

Print `doc i: n` for each text, and the total. Then count the same texts with a plain loop in `main` and print
`same as the plain loop: true` if the two results are equal.

With the texts of `bonus-solution.cpp` it prints:

```
doc 0: 3
doc 1: 4
doc 2: 1
doc 3: 5
doc 4: 5
doc 5: 2
doc 6: 8
doc 7: 1
total: 29 words
same as the plain loop: true
```

Hint: a `std::jthread` joins when it is destroyed, so keep the threads in a `std::vector<std::jthread>` that you clear, or
put them in a block that ends before you read `counts`.

A solution is in `bonus-solution.cpp`.
