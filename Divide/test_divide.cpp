// test_divide.cpp — written by Student 6
// Standalone test main for divide (A * B^-1)
#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "Divide.h"
using namespace std;

int main() {
    // Test A / A == Identity matrix [1 0; 0 1]
    Matrix A(2, 2);
    A.set(0, 0, Complex(1, 1));   A.set(0, 1, Complex(-2.5, 0));
    A.set(1, 0, Complex(4, -1));  A.set(1, 1, Complex(5.2, 2));

    Matrix I = divide(A, A);

    cout << "I(0,0) = " << I.get(0, 0).toString() << " (Expected: 1)" << endl;
    cout << "I(0,1) = " << I.get(0, 1).toString() << " (Expected: 0)" << endl;
    cout << "I(1,1) = " << I.get(1, 1).toString() << " (Expected: 1)" << endl;

    if (I.get(0, 0) == Complex(1) && I.get(0, 1) == Complex(0) &&
        I.get(1, 0) == Complex(0) && I.get(1, 1) == Complex(1))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
