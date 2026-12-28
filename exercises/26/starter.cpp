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
        // TODO 1: cols_ is the length of the first row. Copy every row into data_,
        //         and throw std::invalid_argument("rows have different lengths")
        //         when a row has another length.
        (void)rows;
    }

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
    const std::vector<double>& data() const { return data_; }

    double& operator()(std::size_t r, std::size_t c) {
        // TODO 2: throw std::out_of_range when r >= rows_ or c >= cols_
        //         element (r, c) is data_[r * cols_ + c]
        (void)r;
        (void)c;
        return data_[0];
    }
    // TODO 2: the same for a const Matrix (returns const double&)

    static Matrix identity(std::size_t n) {
        // TODO 3: n x n, 1.0 on the diagonal, 0.0 everywhere else
        return Matrix(n, n);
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
