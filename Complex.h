
#ifndef COMPLEX_H
#define COMPLEX_H
#include <cmath>

class Complex {
private:
    float re;   
    float im;   

public:
   
    Complex(float r = 0, float i = 0) : re(r), im(i) {}

    
    float real() const { return re; }
    float imag() const { return im; }

  
    Complex operator+(const Complex& o) const { return Complex(re + o.re, im + o.im); }

   
    Complex operator-(const Complex& o) const { return Complex(re - o.re, im - o.im); }

  
    Complex operator*(const Complex& o) const {
        return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
    }

   
    Complex operator/(const Complex& o) const {
        double den = (double)o.re * o.re + (double)o.im * o.im;
        double r = ((double)re * o.re + (double)im * o.im) / den;
        double i = ((double)im * o.re - (double)re * o.im) / den;
        return Complex((float)r, (float)i);
    }

    
    double magnitude() const { return std::sqrt((double)re * re + (double)im * im); }

    
    bool isFinite() const { return std::isfinite(re) && std::isfinite(im); }
};
#endif
