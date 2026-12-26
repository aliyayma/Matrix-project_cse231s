#ifndef MATRIX_H
#define MATRIX_H
#include "Complex.h"

const int MAX_SIZE = 100;

class Matrix {
private:
    int rows, cols;
    Complex data[MAX_SIZE][MAX_SIZE];

public:
    Matrix() : rows(0), cols(0) {}

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    bool isSquare() const { return rows == cols; }

   
    void resize(int r, int c) { rows = r; cols = c; }

   
    Complex get(int i, int j) const { return data[i][j]; }
    void set(int i, int j, const Complex& v) { data[i][j] = v; }
};
#endif
