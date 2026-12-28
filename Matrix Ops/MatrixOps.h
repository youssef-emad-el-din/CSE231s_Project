// Student 4: Matrix Multiplication & Power
#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

#include "Matrix.h"

inline Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.getCols() != b.getRows()) error();
    Matrix c(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < b.getCols(); j++) {
            Complex sum;
            for (int k = 0; k < a.getCols(); k++)
                sum = sum + a.get(i, k) * b.get(k, j);
            c.set(i, j, sum);
        }
    return c;
}

inline Matrix power(const Matrix& a, int x) {
    if (!a.isSquare() || x < 1) error();
    Matrix result = a;
    for (int i = 1; i < x; i++) result = multiply(result, a);
    return result;
}

#endif
