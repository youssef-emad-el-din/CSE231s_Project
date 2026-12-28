// Student 3: Input Parsing & Output Formatting
#ifndef MATRIX_PARSER_H
#define MATRIX_PARSER_H

#include "Matrix.h"

inline bool isNumber(string s) {
    int start = (!s.empty() && (s[0] == '+' || s[0] == '-')) ? 1 : 0;
    int digits = 0, dots = 0;
    for (int i = start; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

inline Complex readNumber(string t) {
    if (t.back() != 'i') {
        if (!isNumber(t)) error();
        return Complex(atof(t.c_str()), 0);
    }
    string body = t.substr(0, t.length() - 1);
    int pos = -1;
    for (int i = 1; i < (int)body.length(); i++)
        if (body[i] == '+' || body[i] == '-') pos = i;

    string realPart = (pos != -1) ? body.substr(0, pos) : "";
    string imPart   = (pos != -1) ? body.substr(pos)    : body;
    if (imPart == "" || imPart == "+") imPart = "1";
    else if (imPart == "-") imPart = "-1";

    if (!isNumber(imPart) || (realPart != "" && !isNumber(realPart))) error();
    return Complex(realPart == "" ? 0 : atof(realPart.c_str()), atof(imPart.c_str()));
}

inline Matrix readMatrix(string s) {
    if (s.length() < 2 || s.front() != '[' || s.back() != ']') error();
    string inside = s.substr(1, s.length() - 2);
    if (inside.empty()) error();

    static Complex grid[MAX][MAX];
    int rows = 0, cols = -1;
    inside += ";";
    string row = "";

    for (char ch : inside) {
        if (ch != ';') { row += ch; continue; }
        if (rows == MAX) error();

        istringstream iss(row);
        string token;
        int count = 0;
        while (iss >> token) {
            if (count == MAX) error();
            grid[rows][count++] = readNumber(token);
        }
        if (count == 0 || (cols != -1 && count != cols)) error();
        cols = count;
        rows++;
        row = "";
    }

    Matrix m(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m.set(i, j, grid[i][j]);
    return m;
}

inline string matrixToString(const Matrix& m) {
    ostringstream out;
    out << "[";
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            out << m.get(i, j).toString();
            if (j < m.getCols() - 1) out << " ";
        }
        if (i < m.getRows() - 1) out << ";";
    }
    out << "]";
    return out.str();
}

inline void printMatrix(const Matrix& m) {
    cout << matrixToString(m);
}

#endif
