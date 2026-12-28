// Bonus 10: quantise, dequantise, and measure the error
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

template <typename T>
class Matrix {
public:
    Matrix(int rows, int cols) : rows_(rows), cols_(cols), data_(rows * cols) {}
    T& at(int r, int c) { return data_[r * cols_ + c]; }
    T at(int r, int c) const { return data_[r * cols_ + c]; }
    int rows() const { return rows_; }
    int cols() const { return cols_; }
private:
    int rows_, cols_;
    std::vector<T> data_;
};

Matrix<std::int8_t> quantize(const Matrix<float>& w, float& scale) {
    float biggest = 0;
    for (int r = 0; r < w.rows(); r++)
        for (int c = 0; c < w.cols(); c++) biggest = std::max(biggest, std::fabs(w.at(r, c)));
    scale = biggest / 127;
    Matrix<std::int8_t> q(w.rows(), w.cols());
    for (int r = 0; r < w.rows(); r++)
        for (int c = 0; c < w.cols(); c++)
            q.at(r, c) = static_cast<std::int8_t>(std::lround(w.at(r, c) / scale));
    return q;
}

Matrix<float> dequantize(const Matrix<std::int8_t>& q, float scale) {
    Matrix<float> w(q.rows(), q.cols());
    for (int r = 0; r < q.rows(); r++)
        for (int c = 0; c < q.cols(); c++) w.at(r, c) = q.at(r, c) * scale;
    return w;
}

float max_error(const Matrix<float>& a, const Matrix<float>& b) {
    float worst = 0;
    for (int r = 0; r < a.rows(); r++)
        for (int c = 0; c < a.cols(); c++) worst = std::max(worst, std::fabs(a.at(r, c) - b.at(r, c)));
    return worst;
}

int main() {
    const float init[8] = {0.12f, -0.50f, 0.33f, 0.90f, -0.27f, 0.05f, -0.81f, 0.44f};
    Matrix<float> w(2, 4);
    for (int i = 0; i < 8; i++) w.at(i / 4, i % 4) = init[i];
    float scale = 0;
    Matrix<std::int8_t> q = quantize(w, scale);   // sets scale first
    Matrix<float> back = dequantize(q, scale);
    for (int r = 0; r < back.rows(); r++)
        for (int c = 0; c < back.cols(); c++) std::cout << back.at(r, c) << (c + 1 < back.cols() ? " " : "\n");
    std::cout << "max error " << max_error(w, back) << "\n";
    const double params = 7e9;
    std::cout << "7B parameters: " << params * sizeof(float) / 1e9 << " GB as float, "
              << params * sizeof(std::int8_t) / 1e9 << " GB as int8\n";
}
