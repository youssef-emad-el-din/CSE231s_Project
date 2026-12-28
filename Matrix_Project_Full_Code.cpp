// CSE231s Matrix Project
#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;

const int MAX = 100;

void error() {
    cout << "ERROR";
    exit(0);
}

string floatToString(float x) {
    double v = round(x * 10000.0) / 10000.0;
    if (fabs(v) < 0.00005) v = 0;
    ostringstream ss;
    ss << setprecision(10) << v;
    return ss.str();
}

// ---------------------------------------------------------------------
// 1. class Complex (Student 1)
// ---------------------------------------------------------------------
class Complex {
private:
    float re, im;
public:
    Complex(float r = 0, float m = 0) : re(r), im(m) {}

    float mag2() const { return re * re + im * im; }
    Complex operator-() const { return Complex(-re, -im); }
    Complex operator+(const Complex& b) const { return Complex(re + b.re, im + b.im); }
    Complex operator-(const Complex& b) const { return Complex(re - b.re, im - b.im); }
    Complex operator*(const Complex& b) const {
        return Complex(re * b.re - im * b.im, re * b.im + im * b.re);
    }
    Complex operator/(const Complex& b) const {
        float d = b.mag2();
        return Complex((re * b.re + im * b.im) / d, (im * b.re - re * b.im) / d);
    }

    string toString() const {
        string rs = floatToString(re), ms = floatToString(im);
        if (ms == "0") return rs;
        if (rs == "0") return ms + "i";
        return (ms[0] == '-') ? (rs + ms + "i") : (rs + "+" + ms + "i");
    }
};

// ---------------------------------------------------------------------
// 2. class Matrix + Basic Operations (Student 2)
// ---------------------------------------------------------------------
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
    bool isSquare() const { return rows == cols; }
};

Matrix addSub(const Matrix& a, const Matrix& b, int sign) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) error();
    Matrix c(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            c.set(i, j, sign == 1 ? a.get(i, j) + b.get(i, j) : a.get(i, j) - b.get(i, j));
    return c;
}

Matrix transpose(const Matrix& a) {
    Matrix t(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            t.set(j, i, a.get(i, j));
    return t;
}

// ---------------------------------------------------------------------
// 3. Parsing & Printing (Student 3)
// ---------------------------------------------------------------------
bool isNumber(string s) {
    int start = (!s.empty() && (s[0] == '+' || s[0] == '-')) ? 1 : 0;
    int digits = 0, dots = 0;
    for (int i = start; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

Complex readNumber(string t) {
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

Matrix readMatrix(string s) {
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

void printMatrix(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.getRows(); i++) {
        for (int j = 0; j < m.getCols(); j++) {
            cout << m.get(i, j).toString();
            if (j < m.getCols() - 1) cout << " ";
        }
        if (i < m.getRows() - 1) cout << ";";
    }
    cout << "]";
}

// ---------------------------------------------------------------------
// 4. Multiply & Power (Student 4)
// ---------------------------------------------------------------------
Matrix multiply(const Matrix& a, const Matrix& b) {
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

Matrix power(const Matrix& a, int x) {
    if (!a.isSquare() || x < 1) error();
    Matrix result = a;
    for (int i = 1; i < x; i++) result = multiply(result, a);
    return result;
}

// ---------------------------------------------------------------------
// 5. Determinant & Inverse (Student 5)
// ---------------------------------------------------------------------
Complex determinant(const Matrix& a) {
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
        if (g[best][k].mag2() < 1e-12f) return Complex(0, 0);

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

Matrix inverse(const Matrix& a) {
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
        if (g[best][k].mag2() < 1e-12f) error();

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

// ---------------------------------------------------------------------
// 6. Divide & Main Controller (Student 6)
// ---------------------------------------------------------------------
Matrix divide(const Matrix& a, const Matrix& b) {
    if (!b.isSquare() || a.getCols() != b.getRows()) error();
    return multiply(a, inverse(b));
}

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
