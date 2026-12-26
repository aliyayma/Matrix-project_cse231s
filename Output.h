
#ifndef OUTPUT_H
#define OUTPUT_H
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include "Matrix.h"
using namespace std;


inline string formatNumber(float v) {
    ostringstream ss;
    ss << fixed << setprecision(4) << v;
    string s = ss.str();
    s.erase(s.find_last_not_of('0') + 1);            
    if (s[s.size() - 1] == '.') s.erase(s.size() - 1); 
    if (s == "-0") s = "0";
    return s;
}


inline string formatComplex(const Complex& z) {
    string re = formatNumber(z.real());
    string im = formatNumber(z.imag());
    if (im == "0") return re;

    if (im == "1") im = "";           
    else if (im == "-1") im = "-";
    im += "i";

    if (re == "0") return im;
    if (im[0] != '-') re += "+";
    return re + im;
}


inline string matrixToString(const Matrix& m) {
    string out = "[";
    for (int i = 0; i < m.getRows(); i++) {
        if (i > 0) out += ";";
        for (int j = 0; j < m.getCols(); j++) {
            if (j > 0) out += " ";
            out += formatComplex(m.get(i, j));
        }
    }
    return out + "]";
}
#endif
