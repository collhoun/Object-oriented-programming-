#include "lab03/fraction.hpp"

#include <cstdlib>

int Fraction::gcd(int a, int b) {
    int t;
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        t = b;
        b = a % b;
        a = t;
    }
    return a;
}

Fraction::Fraction(int num, int den) : numerator(num), denominator(den) {
    if (denominator == 0)
        denominator = 1;  // по хорошему стоит кинуть исключение
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
    int nod = gcd(numerator, denominator);
    numerator /= nod;
    denominator /= nod;
}

bool Fraction::operator==(const Fraction& other) const {
    return (other.numerator == numerator) && (other.denominator == denominator);
}

std::ostream& operator<<(std::ostream& stream, const Fraction& fraction) {
    stream << fraction.numerator;
    if (fraction.denominator != 1) {
        stream << '/' << fraction.denominator;
    }
    return stream;
}