
#ifndef PARSER_H
#define PARSER_H
#include <cstdlib>
#include <cfloat>
#include <string>
#include "Matrix.h"
using namespace std;

inline string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}


inline bool parseReal(const string& s, float& value) {
    if (s.empty() || s.find_first_not_of("0123456789.+-eE") != string::npos) return false;
    char* end = 0;
    double d = strtod(s.c_str(), &end);
    if (*end != '\0' || fabs(d) > FLT_MAX) return false;
    value = (float)d;
    return true;
}


inline bool parseElement(const string& s, Complex& out) {
    float re = 0, im = 0;
    if (s.empty()) return false;

    if (s[s.size() - 1] != 'i') {              
        if (!parseReal(s, re)) return false;
        out = Complex(re, 0);
        return true;
    }

    string body = s.substr(0, s.size() - 1);   

  
    size_t split = 0;
    for (size_t k = body.size(); k-- > 1; ) {
        if ((body[k] == '+' || body[k] == '-') && body[k - 1] != 'e' && body[k - 1] != 'E') {
            split = k;
            break;
        }
    }
    if (split > 0 && !parseReal(body.substr(0, split), re)) return false;

    string imText = body.substr(split);
    if (imText == "" || imText == "+") im = 1;         
    else if (imText == "-") im = -1;                  
    else if (!parseReal(imText, im)) return false;

    out = Complex(re, im);
    return true;
}


inline bool parseMatrix(const string& line, Matrix& m) {
    string s = trim(line);
    if (s.size() < 3 || s[0] != '[' || s[s.size() - 1] != ']') return false;

    int row = 0, col = 0, width = -1;  
    string token;

    for (size_t k = 1; k < s.size(); k++) {
        char ch = s[k];
        bool endRow = (ch == ';' || k == s.size() - 1);
        bool endValue = endRow || ch == ' ' || ch == '\t';

        if (!endValue) { token += ch; continue; }

        if (!token.empty()) {                       
            Complex v;
            if (row >= MAX_SIZE || col >= MAX_SIZE || !parseElement(token, v)) return false;
            m.set(row, col, v);
            col++;
            token = "";
        }
        if (endRow) {
            if (col == 0) return false;            
            if (width == -1) width = col;
            else if (col != width) return false;    
            row++;
            col = 0;
        }
    }
    m.resize(row, width);
    return true;
}
#endif
