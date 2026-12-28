// Student 5: Determinant & Inverse (Gaussian / Gauss-Jordan Elimination)
#ifndef MATRIX_SOLVER_H
#define MATRIX_SOLVER_H

#include <algorithm>
#include "Matrix.h"

inline Complex determinant(const Matrix& a) {
    if (!a.isSquare()) error();
    int n = a.getRows();
    static Complex g[MAX][MAX];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) g[i][j] = a.get(i, j);

    Complex det(1, 0);
    for (int k = 0; k < n; k++) {
        int best = k;
        for (int i = k + 1; i < n; i++)
            if (g[i][k].mag2() > g[best][k].mag2()) best = i;
        if (g[best][k].mag2() < 1e-10f) return Complex(0, 0);

        if (best != k) {
            for (int j = 0; j < n; j++) swap(g[k][j], g[best][j]);
            det = -det;
        }
        for (int i = k + 1; i < n; i++) {
            Complex f = g[i][k] / g[k][k];
            for (int j = k; j < n; j++) g[i][j] = g[i][j] - f * g[k][j];
        }
        det = det * g[k][k];
    }
    return det;
}

inline Matrix inverse(const Matrix& a) {
    if (!a.isSquare()) error();
    int n = a.getRows();
    static Complex g[MAX][2 * MAX];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < 2 * n; j++)
            g[i][j] = (j < n) ? a.get(i, j) : Complex(j - n == i ? 1 : 0, 0);

    for (int k = 0; k < n; k++) {
        int best = k;
        for (int i = k + 1; i < n; i++)
            if (g[i][k].mag2() > g[best][k].mag2()) best = i;
        if (g[best][k].mag2() < 1e-10f) error();

        if (best != k)
            for (int j = 0; j < 2 * n; j++) swap(g[k][j], g[best][j]);

        Complex pivot = g[k][k];
        for (int j = 0; j < 2 * n; j++) g[k][j] = g[k][j] / pivot;

        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            Complex f = g[i][k];
            for (int j = 0; j < 2 * n; j++) g[i][j] = g[i][j] - f * g[k][j];
        }
    }

    Matrix res(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) res.set(i, j, g[i][j + n]);
    return res;
}

#endif
