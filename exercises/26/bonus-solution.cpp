// Bonus 26: row, column and sum of a Matrix (the class is copied from lesson 26, with three new functions)
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

class Matrix {
public:
    Matrix(std::initializer_list<std::initializer_list<double>> rows) : rows_(rows.size()) {
        cols_ = rows.size() == 0 ? 0 : rows.begin()->size();
        for (const auto& row : rows) {
            if (row.size() != cols_) throw std::invalid_argument("rows have different lengths");
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }
    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
    double operator()(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }

    std::vector<double> row(std::size_t r) const {
        if (r >= rows_) throw std::out_of_range("index " + std::to_string(r) + " is outside " + std::to_string(rows_) + " rows");
        return std::vector<double>(data_.begin() + static_cast<std::ptrdiff_t>(r * cols_), data_.begin() + static_cast<std::ptrdiff_t>((r + 1) * cols_));
    }
    std::vector<double> col(std::size_t c) const {
        if (c >= cols_) throw std::out_of_range("index " + std::to_string(c) + " is outside " + std::to_string(cols_) + " columns");
        std::vector<double> out;
        for (std::size_t r = 0; r < rows_; ++r) out.push_back(data_[r * cols_ + c]);
        return out;
    }
    double sum() const { return std::accumulate(data_.begin(), data_.end(), 0.0); }

private:
    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    std::vector<double> data_;
};

void show(const std::string& label, const std::vector<double>& v) {
    std::cout << label << ":";
    for (double x : v) std::cout << ' ' << x;
    std::cout << "\n";
}

int main() {
    Matrix m = {{1, 2, 3}, {4, 5, 6}};
    show("row 1", m.row(1));
    show("col 2", m.col(2));
    std::cout << "sum: " << m.sum() << "\n";
    try {
        m.row(5);
    } catch (const std::out_of_range& e) {
        std::cout << "row 5: " << e.what() << "\n";
    }
}
