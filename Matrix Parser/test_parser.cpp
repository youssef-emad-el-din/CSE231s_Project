// test_parser.cpp — written by Student 3
// Standalone test main for readMatrix and matrixToString
#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "MatrixParser.h"
using namespace std;

int main() {
    string input = "[1 -2.5;3+4i -2i]";
    Matrix M = readMatrix(input);
    string output = matrixToString(M);

    cout << "Parsed rows x cols: " << M.getRows() << "x" << M.getCols() << endl;
    cout << "Formatted output:   " << output << endl;

    if (M.getRows() == 2 && M.getCols() == 2 &&
        M.get(1, 0) == Complex(3, 4) && M.get(1, 1) == Complex(0, -2) &&
        output == "[1 -2.5;3+4i -2i]")
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
