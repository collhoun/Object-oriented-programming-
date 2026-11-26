#include "lab05/payload.hpp"

#include <cstdint>
#include <cstdlib>
#include <ostream>
#include <stdexcept>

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
        throw std::invalid_argument("Denominator must not be zero");
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
    int nod = gcd(numerator, denominator);
    numerator /= nod;
    denominator /= nod;
    ++counter;
}

Fraction::Fraction(const Fraction& other) : Fraction(other.numerator, other.denominator) {
}

bool Fraction::operator==(const Fraction& other) const {
    return (other.numerator == numerator) && (other.denominator == denominator);
}

bool Fraction::operator<(const Fraction& other) const {
    auto left = static_cast<std::int64_t>(numerator) * other.denominator;
    auto right = static_cast<std::int64_t>(other.numerator) * denominator;
    return left < right;
}

Fraction::~Fraction() {
    --counter;
}

std::ostream& operator<<(std::ostream& out, const Fraction& value) {
    return out << value.numerator << ' ' << value.denominator;
}