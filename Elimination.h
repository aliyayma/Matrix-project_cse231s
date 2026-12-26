
#ifndef ELIMINATION_H
#define ELIMINATION_H
#include <cmath>
#include <complex>
#include "Matrix.h"


typedef std::complex<double> Num;

const double SINGULAR_LIMIT = 1e-6;


inline bool gaussJordan(const Matrix& a, Num& det, Matrix* inv) {
    static Num w[MAX_SIZE][2 * MAX_SIZE];   
    static double scale[MAX_SIZE];          
    int n = a.getRows();
    det = 1;

    
    for (int i = 0; i < n; i++) {
        scale[i] = 0;
        for (int j = 0; j < n; j++) {
            w[i][j] = Num(a.get(i, j).real(), a.get(i, j).imag());
            w[i][n + j] = (i == j) ? 1.0 : 0.0;
            if (std::abs(w[i][j]) > scale[i]) scale[i] = std::abs(w[i][j]);
        }
        if (scale[i] == 0) { det = 0; return false; }  
    }

    for (int k = 0; k < n; k++) {
      
        int p = k;
        for (int i = k + 1; i < n; i++)
            if (std::abs(w[i][k]) / scale[i] > std::abs(w[p][k]) / scale[p]) p = i;

        if (std::abs(w[p][k]) / scale[p] < SINGULAR_LIMIT) { det = 0; return false; }

        if (p != k) {                      
            for (int j = 0; j < 2 * n; j++) std::swap(w[p][j], w[k][j]);
            std::swap(scale[p], scale[k]);
            det = -det;
        }

        
        Num pivot = w[k][k];
        det *= pivot;

       
        for (int j = 0; j < 2 * n; j++) w[k][j] /= pivot;

        
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            Num factor = w[i][k];
            for (int j = 0; j < 2 * n; j++) w[i][j] -= factor * w[k][j];
        }
    }

   
    if (inv != 0) {
        inv->resize(n, n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                inv->set(i, j, Complex((float)w[i][n + j].real(), (float)w[i][n + j].imag()));
    }
    return true;
}


inline bool determinant(const Matrix& a, Complex& result) {
    if (!a.isSquare()) return false;
    Num det;
    gaussJordan(a, det, 0);
    result = Complex((float)det.real(), (float)det.imag());
    return true;
}


inline bool inverseMatrix(const Matrix& a, Matrix& result) {
    if (!a.isSquare()) return false;
    Num det;
    return gaussJordan(a, det, &result);
}
#endif
