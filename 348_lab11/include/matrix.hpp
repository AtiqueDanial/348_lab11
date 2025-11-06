#pragma once

#include <vector>
#include <string>
#include <iostream>

// Matrix class stores an N x N matrix of ints.
class Matrix {
private:
    std::vector<std::vector<int>> data;   // matrix elements

public:
    Matrix();                 // default: empty matrix
    Matrix(int n);            // n x n matrix initialized to 0

    int size() const;         // return N
    int get(int r, int c) const;
    void set(int r, int c, int value);

    // Practice 1: read two matrices from a user-specified file
    static void readMatricesFromFile(const std::string &filename,
                                     Matrix &A, Matrix &B);

    // Display matrix with nicely aligned columns
    void print(std::ostream &os = std::cout) const;

    // Practice 2: operator overloading for matrix addition
    Matrix operator+(const Matrix &other) const;

    // Practice 3: operator overloading for matrix multiplication
    Matrix operator*(const Matrix &other) const;

    // Practice 4: sums of main and secondary diagonals
    int sumMainDiagonal() const;
    int sumSecondaryDiagonal() const;
};

// Practice 5: swap rows (Matrix passed by value so original is not modified)
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1);

// Practice 6: swap columns (Matrix passed by value)
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1);

// Practice 7: update an element (defaults row=0, col=0, newValue=100)
Matrix updateElement(Matrix m, int row = 0, int col = 0, int newValue = 100);
