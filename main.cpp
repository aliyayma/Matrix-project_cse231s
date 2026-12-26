
#include <iostream>
#include <string>
#include "Matrix.h"
#include "Parser.h"
#include "Output.h"
#include "BasicOps.h"
#include "ProductOps.h"
#include "Elimination.h"
using namespace std;


int fail() {
    cout << "ERROR" << endl;
    return 0;
}


bool readMatrix(Matrix& m) {
    string line;
    return getline(cin, line) && parseMatrix(line, m);
}


bool readPower(long long& x) {
    string line;
    if (!getline(cin, line)) return false;
    line = trim(line);
    if (line.empty() || line.size() > 9 ||
        line.find_first_not_of("0123456789") != string::npos) return false;
    x = atoll(line.c_str());
    return x > 0;
}


int printResult(const Matrix& m) {
    for (int i = 0; i < m.getRows(); i++)
        for (int j = 0; j < m.getCols(); j++)
            if (!m.get(i, j).isFinite()) return fail();
    cout << matrixToString(m) << endl;
    return 0;
}

int main() {
    static Matrix a, b, result;    

    if (!readMatrix(a)) return fail();

    string op;
    if (!getline(cin, op)) return fail();
    op = trim(op);
    if (op.size() != 1) return fail();

    bool ok = false;
    switch (op[0]) {
        case '+': ok = readMatrix(b) && addMatrices(a, b, result);      break;
        case '-': ok = readMatrix(b) && subtractMatrices(a, b, result); break;
        case '*': ok = readMatrix(b) && multiplyMatrices(a, b, result); break;
        case '/': ok = readMatrix(b) && divideMatrices(a, b, result);   break;
        case '^': {
            long long x = 0;
            ok = readPower(x) && powerMatrix(a, x, result);
            break;
        }
        case 'T': transposeMatrix(a, result); ok = true;                break;
        case 'I': ok = inverseMatrix(a, result);                        break;
        case 'D': {                      
            Complex det;
            if (!determinant(a, det) || !det.isFinite()) return fail();
            cout << formatComplex(det) << endl;
            return 0;
        }
        default: ok = false;              
    }
    if (!ok) return fail();
    return printResult(result);
}
