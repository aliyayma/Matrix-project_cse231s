// test_elimination.cpp - written by mahmoud taalab 2501159
// Tests determinant and inverse with sample input.
#include <iostream>
#include <string>
#include "Parser.h"
#include "Output.h"
#include "Elimination.h"
using namespace std;

// Prints the expected and actual text, then PASS or FAIL.
void check(const string& expected, const string& actual) {
    cout << "Expected: " << expected << "  Actual: " << actual
         << (expected == actual ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, r;
    Complex d;
    parseMatrix("[1 -2.5;4 5.2]", a);
    determinant(a, d);    check("15.2", formatComplex(d));
    inverseMatrix(a, r);  check("[0.3421 0.1645;-0.2632 0.0658]", matrixToString(r));
    parseMatrix("[1 2 3;4 5 6;7 8 9]", a);
    determinant(a, d);    check("0", formatComplex(d));
    check("0", inverseMatrix(a, r) ? "1" : "0");   
    return 0;
}
