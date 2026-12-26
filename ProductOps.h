
#ifndef PRODUCTOPS_H
#define PRODUCTOPS_H
#include "Matrix.h"
#include "Elimination.h"


inline bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getCols() != b.getRows()) return false;
    result.resize(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < b.getCols(); j++) {
            Complex sum;                       // starts at 0 k++)
                sum = sum + a.get(i, k) * b.get(k, j);
            result.set(i, j, sum);
        }
    return true;
}


inline bool powerMatrix(const Matrix& a, long long x, Matrix& result) {
    if (!a.isSquare() || x < 1) return false;
    static Matrix base, temp;
    base = a;
    bool started = false;                     
    while (x > 0) {
        if (x % 2 == 1) {
            if (!started) { result = base; started = true; }
            else { multiplyMatrices(result, base, temp); result = temp; }
        }
        x /= 2;
        if (x > 0) { multiplyMatrices(base, base, temp); base = temp; }
    }
    return true;
}


inline bool divideMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    static Matrix inv;
    if (a.getCols() != b.getRows() || !inverseMatrix(b, inv)) return false;
    return multiplyMatrices(a, inv, result);
}
#endif
