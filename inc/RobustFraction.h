#ifndef ROBUSTFRACTION_H
#define ROBUSTFRACTION_H

#include <iostream>
using namespace std;

class Fraction {   
    private:
        int numerator = 0;
        int denominator = 1;

    int greatestCommonDivisor(int a, int b) {
        if (b == 0)
            return abs(a);
        return abs(greatestCommonDivisor(b, a % b));
    }
    void simplify() {
        if (denominator < 0) {
            numerator *= -1;
        }

        int gcd = greatestCommonDivisor(numerator, denominator);
        numerator /= gcd;
        denominator /= gcd;
    }

    public:
        Fraction() {};

        Fraction(int numerator, int denominator) {
            this->numerator = numerator;
            this->denominator = denominator;
        }

    friend ostream& operator<<(ostream& out, Fraction& fraction) {
        if (fraction.denominator == 1) {
            out << fraction.numerator;
            return out;
        }
        else if (fraction.numerator >= fraction.denominator) {
            int integer = fraction.numerator % fraction.denominator;
            fraction.numerator = fraction.numerator - fraction.denominator;
            out << integer << " and " << fraction.numerator << '/' << fraction.denominator;
            return out;
        }
        else {
            out << fraction.numerator << '/' << fraction.denominator;
            return out;
        }
    }

    friend istream& operator>>(istream& in, Fraction& fraction) {
        cout << "Enter a fraction, n/d. Begin with numerator: ";
        in >> fraction.numerator;
        cout << endl << "Now the denominator: ";
        in >> fraction.denominator;
        if (fraction.denominator == 0) {
            cout << endl << "The denominator can't be a zero. Setting it to 1";
            fraction.denominator = 1;
        };
        return in;
    }

    friend Fraction operator+(Fraction op1, Fraction op2) {
        int	n = op1.numerator * op2.denominator + op1.denominator * op2.numerator;
        int	d = op1.denominator * op2.denominator;
        Fraction op3(n, d);
        op3.simplify();
        return op3;
    }

    friend Fraction operator-(Fraction op1, Fraction op2){
        int n = op1.numerator * op2.denominator - op1.denominator * op2.numerator;
        int	d = op1.denominator * op2.denominator;
        Fraction op3(n, d);
        op3.simplify();
        return op3;
    }

    friend Fraction operator*(Fraction op1, Fraction op2) {
        int n = op1.numerator * op2.numerator;
        int d = op1.denominator * op2.denominator;
        Fraction op3(n, d);
        op3.simplify();
        return op3;
    }

    friend Fraction operator/(Fraction op1, Fraction op2){
        int n = op1.numerator * op2.denominator;
        int d = op1.denominator * op2.numerator;
        Fraction op3(n, d);
        op3.simplify();
        return op3;
    }

    operator double() {
        return static_cast<double>(numerator) / denominator;
    }

    Fraction& operator+=(Fraction fraction) {
        *this = *this + fraction;
        return *this;
    }

    Fraction& operator-=(Fraction fraction) {
        *this = *this - fraction;
        return *this;
    }

    Fraction& operator*=(Fraction fraction) {
        *this = *this * fraction;
        return *this;
    }

    Fraction& operator/=(Fraction fraction) {
        *this = *this / fraction;
        return *this;
    }

    Fraction& operator++() {
        numerator += denominator;
        simplify(); 
        return *this; 
    }

    Fraction operator++(int) {
        Fraction tmp(*this); 
        ++(*this); 
        return tmp;
    }

    Fraction& operator--() {
        numerator -= denominator;
        simplify(); 
        return *this;
    }

    Fraction operator--(int) {
        Fraction tmp(*this);
        --(*this);
        return tmp;
    }
};
#endif