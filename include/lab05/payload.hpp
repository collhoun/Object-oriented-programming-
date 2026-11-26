#pragma once
#include <ostream>
class Fraction {
    inline static int counter{0};

   public:
    int numerator;
    int denominator;
    int gcd(int a, int b);

    Fraction(int num = 0, int den = 1);
    Fraction(const Fraction& other);
    Fraction& operator=(const Fraction& other) = default;
    ~Fraction();
    bool operator<(const Fraction& other) const;
    bool operator==(const Fraction& other) const;
    static int liveCount() noexcept {
        return counter;
    }
    friend std::ostream& operator<<(std::ostream& out, const Fraction& value);
    // критерий - значение в [lo, hi)
    // доступ к полям для критерия: критерий получает запись по константной
    // ссылке, поэтому все читающие методы должны быть const
};