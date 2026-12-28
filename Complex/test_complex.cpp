// test_complex.cpp — written by Student 1
// Standalone test main for class Complex
#include <iostream>
#include "Complex.h"
using namespace std;

int main() {
    Complex a(3, 4);     // 3+4i
    Complex b(1, -2);    // 1-2i

    Complex sum = a + b; // Expected: 4+2i
    Complex mul = a * b; // Expected: 11-2i
    Complex div = a / b; // Expected: -1+2i

    cout << "a + b = " << sum.toString() << " (Expected: 4+2i)" << endl;
    cout << "a * b = " << mul.toString() << " (Expected: 11-2i)" << endl;
    cout << "a / b = " << div.toString() << " (Expected: -1+2i)" << endl;

    if (sum == Complex(4, 2) && mul == Complex(11, -2) && div == Complex(-1, 2))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
