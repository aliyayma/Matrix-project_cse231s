// test_complex.cpp - christina ashraf 2500365
// Tests the class Complex with sample input. 
#include <iostream>
#include <string>
#include "Output.h"
using namespace std;

// Prints the expected and actual text, then PASS or FAIL.
void check(const string& expected, const string& actual) {
    cout << "Expected: " << expected << "  Actual: " << actual
         << (expected == actual ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Complex a(1, 2), b(3, -4);
    check("4-2i",  formatComplex(a + b));
    check("-2+6i", formatComplex(a - b));
    check("11+2i", formatComplex(a * b));
    check("-0.2+0.4i", formatComplex(a / b));
    return 0;
}
