// Exercise 5 solution: deep copies for ScoreList, the similarity scores of search results.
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

    // a deep copy: the copy gets its own block
    ScoreList(const ScoreList& other)
        : scores_(new float[other.size_]), size_(other.size_) {
        for (int i = 0; i < size_; i++) scores_[i] = other.scores_[i];
    }

    ScoreList& operator=(const ScoreList& other) {
        if (this == &other) return *this;
        float* fresh = new float[other.size_];
        for (int i = 0; i < other.size_; i++) fresh[i] = other.scores_[i];
        delete[] scores_;
        scores_ = fresh;
        size_ = other.size_;
        return *this;
    }

    ScoreList boosted(float k) const {
        ScoreList out = *this;          // the copy constructor
        for (int i = 0; i < size_; i++) out.scores_[i] *= k;
        return out;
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
