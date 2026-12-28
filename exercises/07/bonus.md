# Bonus exercise 7: an ensemble of three review classifiers

An ensemble asks several models the same question and takes the majority vote. Write `ensemble.cpp` with a base class
`Classifier` that has `virtual std::string name() const`, `virtual std::string vote(const std::string& review) const`
(returns `"good"` or `"bad"`) and a virtual destructor, and three classes derived from it:

- `KeywordClassifier`: `"bad"` if the review contains `"broken"`, `"slow"` or `"refund"`, else `"good"`.
- `ExclaimClassifier`: `"good"` if the review contains `'!'`, else `"bad"`.
- `LengthClassifier`: `"good"` if the review is at least 20 characters long, else `"bad"`.

Keep one object of each in a `std::vector<const Classifier*>`, and for each review print every vote and the majority.
With the reviews `"Love it, works great!"`, `"broken after a day"` and `"slow but it does the job well"`, it prints
exactly:

```
"Love it, works great!"
  keywords: good  exclaim: good  length: good  -> good
"broken after a day"
  keywords: bad  exclaim: bad  length: bad  -> bad
"slow but it does the job well"
  keywords: bad  exclaim: bad  length: good  -> bad
```

A solution is in `bonus-solution.cpp`.
