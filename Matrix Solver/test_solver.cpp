// test_solver.cpp — written by Student 5
// Standalone test main for determinant and inverse
#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "MatrixSolver.h"
using namespace std;

int main() {
    // Examples 4 & 5 from PDF: [1 -2.5; 4 5.2]
    // Expected Determinant = 15.2
    // Expected Inverse = [0.3421 0.1645; -0.2632 0.0658]
    Matrix A(2, 2);
    A.set(0, 0, Complex(1));    A.set(0, 1, Complex(-2.5));
    A.set(1, 0, Complex(4));    A.set(1, 1, Complex(5.2));

    Complex det = determinant(A);
    Matrix inv = inverse(A);

    cout << "Determinant = " << det.toString() << " (Expected: 15.2)" << endl;
    cout << "Inv(0,0)    = " << inv.get(0, 0).toString() << " (Expected: 0.3421)" << endl;
    cout << "Inv(1,0)    = " << inv.get(1, 0).toString() << " (Expected: -0.2632)" << endl;

    if (det == Complex(15.2) && inv.get(0, 0) == Complex(0.3421) && inv.get(1, 0) == Complex(-0.2632))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
