// Exercise 26: finish a small Matrix class.
//   The numbers live in one flat vector, row by row (row-major).
//   TODO 1: the initializer_list constructor: copy every row into data_,
//           and throw std::invalid_argument when a row has a different length
//   TODO 2: operator(): throw std::out_of_range when r or c is too big,
//           otherwise return element (r, c), which is at r * cols_ + c.
//           Write it for a const Matrix too.
//   TODO 3: Matrix::identity(n): n x n, ones on the diagonal, zeros elsewhere
// Then run:  python3 check.py
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <vector>

class Matrix {
public:
    Matrix(std::size_t rows, std::size_t cols, double fill = 0.0) : rows_(rows), cols_(cols), data_(rows * cols, fill) {}

    Matrix(std::initializer_list<std::initializer_list<double>> rows) : rows_(rows.size()) {
        cols_ = rows.size() == 0 ? 0 : rows.begin()->size();
        for (const auto& row : rows) {
            if (row.size() != cols_) throw std::invalid_argument("rows have different lengths");
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
    const std::vector<double>& data() const { return data_; }

    double& operator()(std::size_t r, std::size_t c) {
        if (r >= rows_ || c >= cols_) throw std::out_of_range("index outside the matrix");
        return data_[r * cols_ + c];
    }
    const double& operator()(std::size_t r, std::size_t c) const {
        if (r >= rows_ || c >= cols_) throw std::out_of_range("index outside the matrix");
        return data_[r * cols_ + c];
    }

    static Matrix identity(std::size_t n) {
        Matrix m(n, n);
        for (std::size_t i = 0; i < n; ++i) m(i, i) = 1.0;
        return m;
    }

private:
    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    std::vector<double> data_;
};

int main() {
    Matrix m = {{1, 2, 3}, {4, 5, 6}};
    std::cout << "m(1, 2) = " << m(1, 2) << "\n";
    Matrix id = Matrix::identity(3);
    std::cout << "identity(3) has " << id.data().size() << " elements, id(1, 1) = " << id(1, 1) << "\n";
}
