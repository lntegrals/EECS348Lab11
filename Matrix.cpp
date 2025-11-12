#include "Matrix.h"
#include <algorithm>
#include <sstream>
#include <cstring>

// Default constructor
Matrix::Matrix() : n(0), data(nullptr) {}

// Construct a matrix of size `size` with all elements initialised to zero
Matrix::Matrix(int size) : n(size) {
    if (n > 0) {
        data = new int[n * n];
        std::fill(data, data + n * n, 0);
    } else {
        data = nullptr;
    }
}

// Copy constructor
Matrix::Matrix(const Matrix &other) : n(other.n) {
    if (n > 0) {
        data = new int[n * n];
        std::copy(other.data, other.data + n * n, data);
    } else {
        data = nullptr;
    }
}

// Move constructor
Matrix::Matrix(Matrix &&other) noexcept : n(other.n), data(other.data) {
    other.n = 0;
    other.data = nullptr;
}

// Destructor
Matrix::~Matrix() {
    delete[] data;
    data = nullptr;
    n = 0;
}

// Copy assignment operator
Matrix &Matrix::operator=(const Matrix &other) {
    if (this != &other) {
        // Release current data
        delete[] data;
        n = other.n;
        if (n > 0) {
            data = new int[n * n];
            std::copy(other.data, other.data + n * n, data);
        } else {
            data = nullptr;
        }
    }
    return *this;
}

// Move assignment operator
Matrix &Matrix::operator=(Matrix &&other) noexcept {
    if (this != &other) {
        delete[] data;
        n = other.n;
        data = other.data;
        other.n = 0;
        other.data = nullptr;
    }
    return *this;
}

// Accessor for element at (row, col)
int Matrix::at(int row, int col) const {
    if (row < 0 || row >= n || col < 0 || col >= n) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data[index(row, col)];
}

// Mutator for element at (row, col)
void Matrix::set(int row, int col, int value) {
    if (row < 0 || row >= n || col < 0 || col >= n) {
        throw std::out_of_range("Matrix index out of range");
    }
    data[index(row, col)] = value;
}

// Addition operator
Matrix Matrix::operator+(const Matrix &rhs) const {
    if (n != rhs.n) {
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    Matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = this->data[i] + rhs.data[i];
    }
    return result;
}

// Multiplication operator
Matrix Matrix::operator*(const Matrix &rhs) const {
    if (n != rhs.n) {
        throw std::invalid_argument("Matrices must have the same dimensions for multiplication");
    }
    Matrix result(n);
    // Standard matrix multiplication: result[i][j] = sum_k (A[i][k] * B[k][j])
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long sum = 0;
            for (int k = 0; k < n; ++k) {
                sum += static_cast<long long>(this->data[index(i, k)]) * rhs.data[rhs.index(k, j)];
            }
            result.data[result.index(i, j)] = static_cast<int>(sum);
        }
    }
    return result;
}

// Swap rows i and j
void Matrix::swapRows(int i, int j) {
    if (i == j) return;
    if (i < 0 || i >= n || j < 0 || j >= n) return;
    for (int col = 0; col < n; ++col) {
        std::swap(data[index(i, col)], data[index(j, col)]);
    }
}

// Swap columns i and j
void Matrix::swapCols(int i, int j) {
    if (i == j) return;
    if (i < 0 || i >= n || j < 0 || j >= n) return;
    for (int row = 0; row < n; ++row) {
        std::swap(data[index(row, i)], data[index(row, j)]);
    }
}

// Update element at (row, col)
void Matrix::update(int row, int col, int newValue) {
    if (row < 0 || row >= n || col < 0 || col >= n) return;
    data[index(row, col)] = newValue;
}

// Sum of main diagonal
int Matrix::sumMainDiagonal() const {
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += data[index(i, i)];
    }
    return static_cast<int>(sum);
}

// Sum of secondary diagonal
int Matrix::sumSecondaryDiagonal() const {
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        int j = n - 1 - i;
        sum += data[index(i, j)];
    }
    return static_cast<int>(sum);
}

// Output operator
std::ostream &operator<<(std::ostream &os, const Matrix &m) {
    // Determine the widest element (by character width) to align columns
    int maxWidth = 0;
    for (int i = 0; i < m.n * m.n; ++i) {
        int value = m.data[i];
        std::ostringstream ss;
        ss << value;
        int len = static_cast<int>(ss.str().size());
        if (len > maxWidth) maxWidth = len;
    }
    // Print each row
    for (int row = 0; row < m.n; ++row) {
        for (int col = 0; col < m.n; ++col) {
            int value = m.data[m.index(row, col)];
            os << std::setw(maxWidth + 2) << value;
        }
        os << '\n';
    }
    return os;
}