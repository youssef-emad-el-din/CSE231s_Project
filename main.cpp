// Student 6: Main Program Integration
// CSE231s Matrix Project
#include "Complex.h"
#include "Matrix.h"
#include "MatrixParser.h"
#include "MatrixOps.h"
#include "MatrixSolver.h"
#include "Divide.h"

string readLine() {
    string s;
    if (!getline(cin, s)) error();
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

int main() {
    Matrix a = readMatrix(readLine());
    string op = readLine();
    if (op.length() != 1) error();

    char c = op[0];
    if (c == '+' || c == '-' || c == '*' || c == '/') {
        Matrix b = readMatrix(readLine());
        if (c == '+') printMatrix(addSub(a, b, 1));
        else if (c == '-') printMatrix(addSub(a, b, -1));
        else if (c == '*') printMatrix(multiply(a, b));
        else printMatrix(divide(a, b));
    } else if (c == '^') {
        string p = readLine();
        if (p.empty() || p.length() > 9) error();
        for (char ch : p) if (ch < '0' || ch > '9') error();
        printMatrix(power(a, atoi(p.c_str())));
    } else if (c == 'T') printMatrix(transpose(a));
    else if (c == 'D') cout << determinant(a).toString();
    else if (c == 'I') printMatrix(inverse(a));
    else error();

    return 0;
}
