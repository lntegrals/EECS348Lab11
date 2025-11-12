# EECS 348 Lab 11 - Matrix Operations

This repository contains a complete C++ implementation for the EECS&nbsp;348 Lab&nbsp;11 assignment.  The goal of the lab is to practise modern C++ features such as classes, operator overloading and basic dynamic memory management.  All required functionality is implemented in a custom `Matrix` class and exercised from `main.cpp`.

## Building

To build the program, run the following commands from within the `lab11` directory on the Cycle server (which provides `g++` and `make`):

```sh
make
```

This will produce an executable named `lab11`.

Alternatively, you can compile directly using `g++`:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Matrix.cpp -o lab11
```

## Running

Execute the program and provide the path to the input file when prompted.  The input file format is:

1. The first line contains a single positive integer `N` specifying the dimension of the matrices.
2. The next `N` lines contain `N×N` integers forming the first matrix (matrix A).
3. The next `N` lines contain `N×N` integers forming the second matrix (matrix B).

The program will:

1. Read both matrices and display them with neatly aligned columns.
2. Compute and display the sum (A&nbsp;+&nbsp;B) using operator overloading.
3. Compute and display the product (A&nbsp;*&nbsp;B) using operator overloading.
4. Compute and display the main and secondary diagonal sums for each matrix.
5. Prompt the user to swap any two rows and display the result on a copy of matrix A.
6. Prompt the user to swap any two columns and display the result on a copy of matrix A.
7. Prompt the user to update an element at a specific row and column to a new value and display the result on a copy of matrix A.

Sample input (`sample.txt`):

```
4
01 02 03 04
05 06 07 08
09 10 11 12
13 14 15 16
13 14 15 16
09 10 11 12
05 06 07 08
01 02 03 04
```

When you run the program with the above file, it will display the original matrices, the sum and product matrices, diagonal sums, and allow you to perform row/column swaps and element updates interactively.

## Files

- `Matrix.h` and `Matrix.cpp` define and implement the `Matrix` class.  The class stores data in a dynamically allocated array and provides methods for common matrix operations without relying on `std::vector` as the underlying container.
- `main.cpp` is the driver program that reads matrices from a file, exercises the `Matrix` class functionality, and interacts with the user.
- `Makefile` simplifies compilation.
- `README.md` provides build and usage instructions.

## Notes

* The code adheres to modern C++ best practices (RAII, move semantics, const‑correctness).  It also includes input validation and clear error messages for invalid input files or indices.
* The program targets C++17 and should compile cleanly with no warnings using a recent `g++` (the Cycle server’s default version at the time of writing).
