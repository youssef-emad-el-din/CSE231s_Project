// Student 6: Matrix Division (A * B^-1)
#ifndef DIVIDE_H
#define DIVIDE_H

#include "MatrixOps.h"
#include "MatrixSolver.h"

inline Matrix divide(const Matrix& a, const Matrix& b) {
    if (!b.isSquare() || a.getCols() != b.getRows()) error();
    return multiply(a, inverse(b));
}

#endif
