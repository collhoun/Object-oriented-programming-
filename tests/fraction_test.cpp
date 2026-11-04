#include "lab03/fraction.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <string>

namespace {
std::string str(const Fraction& f) {
    std::ostringstream os;
    os << f;
    return os.str();
}
}  // namespace

// ---------- конструкторы ----------

TEST(FractionTest, DefaultIsZero) {
    Fraction f;
    EXPECT_EQ(f, Fraction(0, 1));
    EXPECT_EQ(str(f), "0");
}

TEST(FractionTest, SingleArgumentIsInteger) {
    EXPECT_EQ(Fraction(5), Fraction(5, 1));
    EXPECT_EQ(str(Fraction(5)), "5");
}

TEST(FractionTest, CopyIsEqualAndIndependent) {
    Fraction a(1, 2);
    Fraction b(a);
    EXPECT_EQ(a, b);
    b = Fraction(3, 4);
    EXPECT_EQ(a, Fraction(1, 2));
    EXPECT_NE(a, b);
}

TEST(FractionTest, AssignmentFromTemporary) {
    Fraction a;
    a = Fraction(2, 6);
    EXPECT_EQ(a, Fraction(1, 3));
}

// ---------- канонизация ----------

TEST(FractionTest, ReducesByGcd) {
    EXPECT_EQ(Fraction(2, 4), Fraction(1, 2));
    EXPECT_EQ(Fraction(6, 9), Fraction(2, 3));
    EXPECT_EQ(Fraction(12, 3), Fraction(4, 1));
}

TEST(FractionTest, NegativeDenominatorMovesSignToNumerator) {
    EXPECT_EQ(Fraction(1, -2), Fraction(-1, 2));
    EXPECT_EQ(Fraction(3, -6), Fraction(-1, 2));
}

TEST(FractionTest, BothNegativeBecomesPositive) {
    EXPECT_EQ(Fraction(-1, -2), Fraction(1, 2));
    EXPECT_EQ(Fraction(-4, -8), Fraction(1, 2));
}

TEST(FractionTest, ZeroHasSingleRepresentation) {
    EXPECT_EQ(Fraction(0, 5), Fraction(0, 1));
    EXPECT_EQ(Fraction(0, -3), Fraction(0, 1));
    EXPECT_EQ(Fraction(0, 5), Fraction(0, -3));
}

TEST(FractionTest, ZeroDenominatorReplacedByOne) {
    EXPECT_EQ(Fraction(3, 0), Fraction(3, 1));
    EXPECT_EQ(Fraction(0, 0), Fraction(0, 1));
}

TEST(FractionTest, LargeValuesDoNotOverflowSignLogic) {
    EXPECT_EQ(Fraction(100000, 100000), Fraction(1, 1));
    EXPECT_EQ(Fraction(100000, -100000), Fraction(-1, 1));
}

TEST(FractionTest, CanonizationIsIdempotent) {
    Fraction a(4, -6);
    Fraction b(a);
    EXPECT_EQ(a, b);
    EXPECT_EQ(str(a), str(b));
    EXPECT_EQ(str(a), "-2/3");
}

// ---------- сравнение ----------

TEST(FractionTest, EqualityOfDifferentNotations) {
    EXPECT_TRUE(Fraction(1, 2) == Fraction(2, 4));
    EXPECT_TRUE(Fraction(1, 2) == Fraction(-3, -6));
}

TEST(FractionTest, Inequality) {
    EXPECT_TRUE(Fraction(1, 2) != Fraction(1, 3));
    EXPECT_TRUE(Fraction(1, 2) != Fraction(-1, 2));
    EXPECT_FALSE(Fraction(1, 2) != Fraction(2, 4));
}

TEST(FractionTest, EqualityIsSymmetricAndReflexive) {
    Fraction a(2, 3), b(4, 6);
    EXPECT_TRUE(a == a);
    EXPECT_TRUE(a == b);
    EXPECT_TRUE(b == a);
}

// ---------- вывод ----------

TEST(FractionTest, OutputFormat) {
    EXPECT_EQ(str(Fraction(1, 2)), "1/2");
    EXPECT_EQ(str(Fraction(-1, 2)), "-1/2");
    EXPECT_EQ(str(Fraction(4, -6)), "-2/3");
    EXPECT_EQ(str(Fraction(-3, 1)), "-3");
    EXPECT_EQ(str(Fraction(6, 3)), "2");
    EXPECT_EQ(str(Fraction(0, 5)), "0");
}

TEST(FractionTest, OutputChaining) {
    std::ostringstream os;
    os << Fraction(1, 2) << ' ' << Fraction(3);
    EXPECT_EQ(os.str(), "1/2 3");
}