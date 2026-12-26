// written by Ali Ayman 2501209
#include <iostream>
#include <string>
#include "Parser.h"
#include "Output.h"
#include "ProductOps.h"
using namespace std;

// Prints the expected and actual text, then PASS or FAIL.
void check(const string& expected, const string& actual) {
    cout << "Expected: " << expected << "  Actual: " << actual
         << (expected == actual ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, r;
    parseMatrix("[1 -2.5;4 5.2]", a);
    multiplyMatrices(a, a, r);  check("[-9 -15.5;24.8 10]", matrixToString(r));
    powerMatrix(a, 2, r);       check("[-9 -15.5;24.8 17.04]", matrixToString(r));
    divideMatrices(a, a, r);    check("[1 0;0 1]", matrixToString(r));
    return 0;
}
