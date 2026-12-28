// Student 1: Complex Class & Number Formatting
#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;

const int MAX = 100;

inline void error() {
    cout << "ERROR";
    exit(0);
}

inline string floatToString(float x) {
    double v = round(x * 10000.0) / 10000.0;
    if (fabs(v) < 0.00005) v = 0;
    ostringstream ss;
    ss << setprecision(10) << v;
    return ss.str();
}

class Complex {
private:
    float re, im;

public:
    Complex(float r = 0, float m = 0) : re(r), im(m) {}

    float getRe() const { return re; }
    float getIm() const { return im; }
    float mag2() const { return re * re + im * im; }

    Complex operator-() const { return Complex(-re, -im); }
    Complex operator+(const Complex& b) const { return Complex(re + b.re, im + b.im); }
    Complex operator-(const Complex& b) const { return Complex(re - b.re, im - b.im); }

    Complex operator*(const Complex& b) const {
        return Complex(re * b.re - im * b.im, re * b.im + im * b.re);
    }

    Complex operator/(const Complex& b) const {
        float d = b.mag2();
        if (d < 1e-12f) error();
        return Complex((re * b.re + im * b.im) / d, (im * b.re - re * b.im) / d);
    }

    bool operator==(const Complex& b) const {
        return fabs(re - b.re) < 1e-3f && fabs(im - b.im) < 1e-3f;
    }

    string toString() const {
        string rs = floatToString(re), ms = floatToString(im);
        if (ms == "0") return rs;
        if (rs == "0") return ms + "i";
        return (ms[0] == '-') ? (rs + ms + "i") : (rs + "+" + ms + "i");
    }
};

#endif
