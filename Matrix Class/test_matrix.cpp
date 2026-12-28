// test_matrix.cpp — written by Student 2
// Standalone test main for class Matrix, addSub, and transpose
#include <iostream>
#include "Complex.h"
#include "Matrix.h"
using namespace std;

int main() {
    // Example 3 from PDF: [1 -2.5; 4 5.2] -> Transpose = [1 4; -2.5 5.2]
    Matrix A(2, 2);
    A.set(0, 0, Complex(1));    A.set(0, 1, Complex(-2.5));
    A.set(1, 0, Complex(4));    A.set(1, 1, Complex(5.2));

    Matrix T = transpose(A);
    Matrix S = addSub(A, A, 1); // A + A

    cout << "T(0,1) = " << T.get(0, 1).toString() << " (Expected: 4)" << endl;
    cout << "T(1,0) = " << T.get(1, 0).toString() << " (Expected: -2.5)" << endl;
    cout << "S(1,1) = " << S.get(1, 1).toString() << " (Expected: 10.4)" << endl;

    if (T.get(0, 1) == Complex(4) && T.get(1, 0) == Complex(-2.5) && S.get(1, 1) == Complex(10.4))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
