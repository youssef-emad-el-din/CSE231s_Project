// test_ops.cpp — written by Student 4
// Standalone test main for multiply and power
#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "MatrixOps.h"
using namespace std;

int main() {
    // Example 2 from PDF: [1 -2.5; 4 5.2] ^ 2 = [-9 -15.5; 24.8 17.04]
    Matrix A(2, 2);
    A.set(0, 0, Complex(1));    A.set(0, 1, Complex(-2.5));
    A.set(1, 0, Complex(4));    A.set(1, 1, Complex(5.2));

    Matrix P = power(A, 2);

    cout << "P(0,0) = " << P.get(0, 0).toString() << " (Expected: -9)" << endl;
    cout << "P(0,1) = " << P.get(0, 1).toString() << " (Expected: -15.5)" << endl;
    cout << "P(1,0) = " << P.get(1, 0).toString() << " (Expected: 24.8)" << endl;
    cout << "P(1,1) = " << P.get(1, 1).toString() << " (Expected: 17.04)" << endl;

    if (P.get(0, 0) == Complex(-9) && P.get(0, 1) == Complex(-15.5) &&
        P.get(1, 0) == Complex(24.8) && P.get(1, 1) == Complex(17.04))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
