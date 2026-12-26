// test_basic.cpp - youhanna george 2500661 , ahmed mahmoud 2500085
// Tests add, subtract and transpose with sample input. 
#include <iostream>
#include <string>
#include "Parser.h"
#include "Output.h"
#include "BasicOps.h"
using namespace std;

// Prints the expected and actual text, then PASS or FAIL.
void check(const string& expected, const string& actual) {
    cout << "Expected: " << expected << "  Actual: " << actual
         << (expected == actual ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, b, r;
    parseMatrix("[1 -2.5;4 5.2]", a);
    parseMatrix("[1 1;1 1]", b);
    addMatrices(a, b, r);       check("[2 -1.5;5 6.2]", matrixToString(r));
    subtractMatrices(a, b, r);  check("[0 -3.5;3 4.2]", matrixToString(r));
    transposeMatrix(a, r);      check("[1 4;-2.5 5.2]", matrixToString(r));
    return 0;
}
