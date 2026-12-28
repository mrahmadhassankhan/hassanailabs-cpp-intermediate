// Exercise 27: matrix maths.
//   TODO 1: operator* (matrix product): (n x k) times (k x m) gives n x m.
//           Throw std::invalid_argument when a.cols() != b.rows().
//   TODO 2: transpose: rows become columns, out(c, r) = a(r, c)
//   TODO 3: add_row: add the 1 x cols bias to every row. Throw
//           std::invalid_argument when bias is not 1 x a.cols().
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
        for (const auto& row : rows) data_.insert(data_.end(), row.begin(), row.end());
    }
    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
    const std::vector<double>& data() const { return data_; }
    double& operator()(std::size_t r, std::size_t c) { return data_[r * cols_ + c]; }
    const double& operator()(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }

private:
    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    std::vector<double> data_;
};

Matrix operator*(const Matrix& a, const Matrix& b) {
    // TODO 1: check a.cols() == b.rows(), then out(i, j) = sum over k of a(i, k) * b(k, j)
    (void)a;
    (void)b;
    return Matrix(1, 1);
}

Matrix transpose(const Matrix& a) {
    // TODO 2: a cols x rows matrix with out(c, r) = a(r, c)
    return a;
}

Matrix add_row(const Matrix& a, const Matrix& bias) {
    // TODO 3: check bias is 1 x a.cols(); add bias(0, c) to every a(r, c)
    (void)bias;
    return a;
}

int main() {
    Matrix a = {{1, 2, 3}, {4, 5, 6}};
    Matrix b = {{7, 8}, {9, 10}, {11, 12}};
    Matrix p = a * b;
    std::cout << "a * b = " << p(0, 0) << " " << p(0, 1) << " / " << p(1, 0) << " " << p(1, 1) << "\n";
}
