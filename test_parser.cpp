// test_parser.cpp - written by carl albert 2401461
// Tests parseMatrix with sample input. 
#include <iostream>
#include <string>
#include "Parser.h"
#include "Output.h"
using namespace std;

// Prints the expected and actual text, then PASS or FAIL.
void check(const string& expected, const string& actual) {
    cout << "Expected: " << expected << "  Actual: " << actual
         << (expected == actual ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix m;
    check("1", parseMatrix("[1 -2.5;4 2+3i]", m) ? "1" : "0");
    check("[1 -2.5;4 2+3i]", matrixToString(m));
    check("0", parseMatrix("[1 -2.5 10;4 5.2]", m) ? "1" : "0");  
    check("0", parseMatrix("[1 abc]", m) ? "1" : "0");            
    check("0", parseMatrix("1 2;3 4", m) ? "1" : "0");            
    return 0;
}
