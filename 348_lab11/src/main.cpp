#include <iostream>
#include <string>
#include "matrix.hpp"

int main() {
    std::string filename;
    std::cout << "Enter input file name: ";
    std::cin >> filename;

    Matrix A, B;

    try {
        Matrix::readMatricesFromFile(filename, A, B);
    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    std::cout << "\nMatrix A:\n";
    A.print();

    std::cout << "\nMatrix B:\n";
    B.print();

    // Practice 2: A + B
    Matrix sum = A + B;
    std::cout << "\nA + B:\n";
    sum.print();

    // Practice 3: A * B
    Matrix product = A * B;
    std::cout << "\nA * B:\n";
    product.print();

    // Practice 4: diagonal sums of A
    std::cout << "\nSum of main diagonal of A: "
              << A.sumMainDiagonal() << '\n';
    std::cout << "Sum of secondary diagonal of A: "
              << A.sumSecondaryDiagonal() << '\n';

    // Practice 5: swap rows (default 0 and 1) – Matrix passed by value
    Matrix rowsSwapped = swapRows(A);
    std::cout << "\nA with rows 0 and 1 swapped:\n";
    rowsSwapped.print();

    // Practice 6: swap columns (default 0 and 1)
    Matrix colsSwapped = swapCols(A);
    std::cout << "\nA with columns 0 and 1 swapped:\n";
    colsSwapped.print();

    // Practice 7: update element (default row=0, col=0, value=100)
    Matrix updated = updateElement(A);
    std::cout << "\nA after updating element (0,0) to 100:\n";
    updated.print();

    return 0;
}
