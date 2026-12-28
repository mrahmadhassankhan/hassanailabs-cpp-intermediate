// Bonus 27: powers of a matrix. Compile with the matrix.hpp of lesson 27 next to this file:
//   g++ -std=c++20 -I../../examples/27 bonus-solution.cpp
#include <iostream>
#include <stdexcept>

#include "matrix.hpp"

Matrix power(const Matrix& m, unsigned n) {
    if (m.rows() != m.cols()) throw std::invalid_argument("matrix must be square");
    Matrix result = Matrix::identity(m.rows());
    for (unsigned i = 0; i < n; ++i) result = result * m;
    return result;
}

int main() {
    Matrix m = {{1, 1}, {1, 0}};
    std::cout << power(m, 10);
    try {
        power(Matrix(2, 3), 2);
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }
}
