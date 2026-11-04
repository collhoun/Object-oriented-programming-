#pragma once
#include <iostream>
class Fraction {
    int numerator;
    int denominator;
    int gcd(int a, int b);

   public:
    Fraction(int num = 0, int den = 1);
    Fraction(const Fraction& other) = default;
    Fraction& operator=(const Fraction& other) = default;

    bool operator==(const Fraction& other) const;
    friend std::ostream& operator<<(std::ostream& stream, const Fraction& fraction);
};