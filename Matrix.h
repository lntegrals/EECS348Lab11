#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <iomanip>
#include <stdexcept>

// A simple square matrix class for integer matrices.
// The Matrix class manages its own memory and exposes
// convenient operations such as addition, multiplication,
// row/column swapping, updating elements, and computing
// diagonal sums. It is intentionally implemented without
// using std::vector as the underlying storage container.
class Matrix {
private:
    int n;        // Dimension of the square matrix
    int *data;    // Pointer to a contiguous block storing n*n integers

    // Helper to compute the linear index into the data array
    inline int index(int row, int col) const {
        return row * n + col;
    }

public:
    // Default constructor: creates an empty matrix with n=0 and null data
    Matrix();

    // Construct a matrix of dimension size. All elements are
    // initialised to zero.
    explicit Matrix(int size);

    // Copy constructor for deep copy semantics
    Matrix(const Matrix &other);

    // Move constructor
    Matrix(Matrix &&other) noexcept;

    // Destructor cleans up allocated memory
    ~Matrix();

    // Copy assignment operator
    Matrix &operator=(const Matrix &other);

    // Move assignment operator
    Matrix &operator=(Matrix &&other) noexcept;

    // Accessor for matrix dimension
    int size() const { return n; }

    // Access element at (row, col). Throws std::out_of_range
    // for invalid indices in debug builds. Indices are 0‑based.
    int at(int row, int col) const;

    // Mutator for element at (row, col). Throws std::out_of_range
    // for invalid indices in debug builds.
    void set(int row, int col, int value);

    // Operator to add two matrices. Requires both matrices to
    // have the same dimensions. Returns a new Matrix containing
    // the sum.
    Matrix operator+(const Matrix &rhs) const;

    // Operator to multiply two matrices. Requires both matrices
    // to have the same dimensions. Returns a new Matrix containing
    // the product.
    Matrix operator*(const Matrix &rhs) const;

    // Swap the rows at indices i and j. Indices are 0‑based.
    // If either index is out of range, the function does nothing.
    void swapRows(int i, int j);

    // Swap the columns at indices i and j. Indices are 0‑based.
    // If either index is out of range, the function does nothing.
    void swapCols(int i, int j);

    // Update the element at (row, col) to newValue. If indices
    // are out of range, the function does nothing.
    void update(int row, int col, int newValue);

    // Compute and return the sum of the main (primary) diagonal
    // elements. The main diagonal consists of elements where
    // row == col.
    int sumMainDiagonal() const;

    // Compute and return the sum of the secondary (antidiagonal)
    // elements. The secondary diagonal consists of elements where
    // row + col == n - 1.
    int sumSecondaryDiagonal() const;

    // Output operator for printing the matrix with neat
    // formatting. Columns are aligned based on the widest
    // element. This is defined as a friend to grant it access
    // to private members.
    friend std::ostream &operator<<(std::ostream &os, const Matrix &m);
};

#endif // MATRIX_H
