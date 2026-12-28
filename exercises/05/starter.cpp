// Exercise 5: deep copies for ScoreList, the similarity scores of search results.
//   TODO 1  the copy constructor is SHALLOW: give the copy its own block
//   TODO 2  copy assignment: do nothing for a = a
//   TODO 3  copy assignment: new block, copy, delete[] the old one, keep the new
//   TODO 4  boosted(k): a COPY with every score times k; *this stays the same
// Then run:  python3 check.py
#include <iostream>

class ScoreList {
public:
    explicit ScoreList(int n) : scores_(new float[n]{}), size_(n) {}
    ~ScoreList() { delete[] scores_; }

    // TODO 1: this copies the pointer only: use new float[other.size_]
    ScoreList(const ScoreList& other)
        : scores_(other.scores_), size_(other.size_) {
        // ... and copy every score of other into scores_
    }

    ScoreList& operator=(const ScoreList& other) {
        // TODO 2: if this == &other, return *this at once
        // TODO 3: get a new block (fresh) of other.size_ floats,
        //   copy every score of other into it,
        //   delete[] the old block,
        //   then keep fresh and other.size_
        //   (new first, delete second: nothing is lost if new fails)
        return *this;
    }

    ScoreList boosted(float k) const {
        // TODO 4: copy *this into a new ScoreList, multiply each
        //   of the copy's scores by k, and return the copy
        return *this;
    }

    int size() const { return size_; }
    float& at(int i) { return scores_[i]; }
    const float* data() const { return scores_; }

private:
    float* scores_;
    int size_;
};

int main() {
    ScoreList results(3);
    results.at(0) = 0.75f;
    results.at(1) = 0.5f;
    results.at(2) = 0.25f;
    ScoreList top = results.boosted(2.0f);
    std::cout << "results[0] = " << results.at(0)
              << ", boosted[0] = " << top.at(0) << "\n";
    return 0;
}
