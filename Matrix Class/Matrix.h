// Student 2: Matrix Class, Addition/Subtraction & Transpose
#ifndef MATRIX_H
#define MATRIX_H

#include "Complex.h"

class Matrix {
private:
    int rows, cols;
    Complex data[MAX][MAX];

public:
    Matrix(int r = 0, int c = 0) : rows(r), cols(c) {}

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    Complex get(int i, int j) const { return data[i][j]; }
    void set(int i, int j, Complex v) { data[i][j] = v; }
    bool isSquare() const { return rows > 0 && rows == cols; }
};

inline Matrix addSub(const Matrix& a, const Matrix& b, int sign) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) error();
    Matrix c(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            c.set(i, j, sign == 1 ? a.get(i, j) + b.get(i, j) : a.get(i, j) - b.get(i, j));
    return c;
}

inline Matrix transpose(const Matrix& a) {
    Matrix t(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            t.set(j, i, a.get(i, j));
    return t;
}

#endif
