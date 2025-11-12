#include "Matrix.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <string>

/*
 * EECS 348 Lab 11 - C++ Programming
 *
 * This program reads two square matrices of the same dimension from
 * a user‑specified file, performs various matrix operations using a
 * custom Matrix class, and displays the results. Operations include
 * addition, multiplication, diagonal sum computation, row and column
 * swapping, and updating a matrix element. The program prompts the
 * user for the file name and optionally for indices used in row and
 * column swaps and the update operation.
 */

int main() {
    std::cout << "EECS 348 Lab 11 - Matrix Operations\n";
    std::cout << "-----------------------------------\n";

    // Prompt for input file name
    std::string filename;
    std::cout << "Enter the input filename: ";
    std::cin >> filename;

    // Open the file
    std::ifstream infile(filename);
    if (!infile) {
        std::cerr << "Error: could not open file '" << filename << "'." << std::endl;
        return 1;
    }

    // Read matrix dimension
    int n;
    if (!(infile >> n) || n <= 0) {
        std::cerr << "Error: invalid matrix size in file." << std::endl;
        return 1;
    }

    // Initialise two matrices
    Matrix A(n);
    Matrix B(n);

    // Read data for A
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int val;
            if (!(infile >> val)) {
                std::cerr << "Error: insufficient data for first matrix." << std::endl;
                return 1;
            }
            A.set(i, j, val);
        }
    }
    // Read data for B
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int val;
            if (!(infile >> val)) {
                std::cerr << "Error: insufficient data for second matrix." << std::endl;
                return 1;
            }
            B.set(i, j, val);
        }
    }
    infile.close();

    // Display the matrices
    std::cout << "\nMatrix A:" << std::endl;
    std::cout << A;
    std::cout << "Matrix B:" << std::endl;
    std::cout << B;

    // Perform and display matrix addition
    try {
        Matrix sum = A + B;
        std::cout << "Sum (A + B):" << std::endl;
        std::cout << sum;
    } catch (const std::exception &e) {
        std::cerr << "Addition error: " << e.what() << std::endl;
    }

    // Perform and display matrix multiplication
    try {
        Matrix product = A * B;
        std::cout << "Product (A * B):" << std::endl;
        std::cout << product;
    } catch (const std::exception &e) {
        std::cerr << "Multiplication error: " << e.what() << std::endl;
    }

    // Compute and display diagonal sums for A and B
    std::cout << "Diagonal sums for Matrix A:" << std::endl;
    std::cout << "  Main diagonal sum: " << A.sumMainDiagonal() << std::endl;
    std::cout << "  Secondary diagonal sum: " << A.sumSecondaryDiagonal() << std::endl;

    std::cout << "Diagonal sums for Matrix B:" << std::endl;
    std::cout << "  Main diagonal sum: " << B.sumMainDiagonal() << std::endl;
    std::cout << "  Secondary diagonal sum: " << B.sumSecondaryDiagonal() << std::endl;

    // Ignore leftover newline in input buffer before getline
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Row swap on a copy of A
    std::cout << "\nRow swap: enter two row indices separated by space (default 0 1): ";
    std::string rowLine;
    std::getline(std::cin, rowLine);
    int r1 = 0, r2 = 1;
    if (!rowLine.empty()) {
        std::stringstream ss(rowLine);
        if (!(ss >> r1 >> r2)) {
            // If parsing fails, revert to defaults
            r1 = 0;
            r2 = 1;
        }
    }
    Matrix rowSwapped = A; // copy by value as required
    rowSwapped.swapRows(r1, r2);
    std::cout << "Matrix A after swapping rows " << r1 << " and " << r2 << ":" << std::endl;
    std::cout << rowSwapped;

    // Column swap on a copy of A
    std::cout << "Column swap: enter two column indices separated by space (default 0 1): ";
    std::string colLine;
    std::getline(std::cin, colLine);
    int c1 = 0, c2 = 1;
    if (!colLine.empty()) {
        std::stringstream ss(colLine);
        if (!(ss >> c1 >> c2)) {
            c1 = 0;
            c2 = 1;
        }
    }
    Matrix colSwapped = A; // copy by value
    colSwapped.swapCols(c1, c2);
    std::cout << "Matrix A after swapping columns " << c1 << " and " << c2 << ":" << std::endl;
    std::cout << colSwapped;

    // Update element on a copy of A
    std::cout << "Update element: enter row index, column index, and new value (default 0 0 100): ";
    std::string updateLine;
    std::getline(std::cin, updateLine);
    int ur = 0, uc = 0, newVal = 100;
    if (!updateLine.empty()) {
        std::stringstream ss(updateLine);
        if (!(ss >> ur >> uc >> newVal)) {
            ur = 0;
            uc = 0;
            newVal = 100;
        }
    }
    Matrix updated = A; // copy by value
    updated.update(ur, uc, newVal);
    std::cout << "Matrix A after updating element (" << ur << ", " << uc << ") to " << newVal << ":" << std::endl;
    std::cout << updated;

    return 0;
}