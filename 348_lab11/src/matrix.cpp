#include "matrix.hpp"

#include <fstream>
#include <iomanip>
#include <stdexcept>

// ----- constructors -----

Matrix::Matrix() : data() {}

Matrix::Matrix(int n) : data(n, std::vector<int>(n, 0)) {}

// ----- basic helpers -----

int Matrix::size() const {
    return static_cast<int>(data.size());
}

int Matrix::get(int r, int c) const {
    return data.at(r).at(c);
}

void Matrix::set(int r, int c, int value) {
    data.at(r).at(c) = value;
}

// ----- file input (Practice 1) -----

void Matrix::readMatricesFromFile(const std::string &filename,
                                  Matrix &A, Matrix &B) {
    std::ifstream fin(filename);
    if (!fin) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    int n;
    if (!(fin >> n)) {
        throw std::runtime_error("Failed to read matrix size");
    }

    A = Matrix(n);
    B = Matrix(n);

    // First N x N matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int x;
            fin >> x;
            A.set(i, j, x);
        }
    }

    // Second N x N matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int x;
            fin >> x;
            B.set(i, j, x);
        }
    }
}

// ----- printing -----

void Matrix::print(std::ostream &os) const {
    int n = size();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            os << std::setw(4) << data[i][j];
        }
        os << '\n';
    }
}

// ----- operator overloading (Practices 2 and 3) -----

Matrix Matrix::operator+(const Matrix &other) const {
    int n = size();
    Matrix result(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            result.set(i, j, get(i, j) + other.get(i, j));
        }
    }

    return result;
}

Matrix Matrix::operator*(const Matrix &other) const {
    int n = size();
    Matrix result(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int sum = 0;
            for (int k = 0; k < n; ++k) {
                sum += get(i, k) * other.get(k, j);
            }
            result.set(i, j, sum);
        }
    }

    return result;
}

// ----- diagonal sums (Practice 4) -----

int Matrix::sumMainDiagonal() const {
    int n = size();
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += get(i, i);
    }
    return sum;
}

int Matrix::sumSecondaryDiagonal() const {
    int n = size();
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += get(i, n - 1 - i);
    }
    return sum;
}

// ----- row / column swap and update (Practices 5–7) -----

Matrix swapRows(Matrix m, int r1, int r2) {
    int n = m.size();
    if (r1 < 0 || r2 < 0 || r1 >= n || r2 >= n) {
        // invalid indices -> return matrix unchanged
        return m;
    }

    for (int c = 0; c < n; ++c) {
        int temp = m.get(r1, c);
        m.set(r1, c, m.get(r2, c));
        m.set(r2, c, temp);
    }
    return m;
}

Matrix swapCols(Matrix m, int c1, int c2) {
    int n = m.size();
    if (c1 < 0 || c2 < 0 || c1 >= n || c2 >= n) {
        // invalid indices -> return matrix unchanged
        return m;
    }

    for (int r = 0; r < n; ++r) {
        int temp = m.get(r, c1);
        m.set(r, c1, m.get(r, c2));
        m.set(r, c2, temp);
    }
    return m;
}

Matrix updateElement(Matrix m, int row, int col, int newValue) {
    int n = m.size();
    if (row >= 0 && col >= 0 && row < n && col < n) {
        m.set(row, col, newValue);
    }
    return m;
}
