
#ifndef BASICOPS_H
#define BASICOPS_H
#include "Matrix.h"


inline bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    result.resize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            result.set(i, j, a.get(i, j) + b.get(i, j));
    return true;
}


inline bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    result.resize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            result.set(i, j, a.get(i, j) - b.get(i, j));
    return true;
}


inline void transposeMatrix(const Matrix& a, Matrix& result) {
    result.resize(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            result.set(j, i, a.get(i, j));
}
#endif
