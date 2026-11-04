#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>

#include "lab03/fraction_set.hpp"

namespace {
std::string str(const FractionSet& s) {
    std::ostringstream os;
    os << s;
    return os.str();
}

FractionSet make(std::initializer_list<Fraction> items) {
    FractionSet s;
    for (const Fraction& f : items) s.add(f);
    return s;
}
}  // namespace

// ---------- 1. пустое множество ----------

TEST(FractionSetTest, EmptySet) {
    FractionSet s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.contains(Fraction(1, 2)));
    EXPECT_FALSE(s(Fraction(1, 2)));
}

// ---------- 2. add ----------

TEST(FractionSetTest, AddNewReturnsTrue) {
    FractionSet s;
    EXPECT_TRUE(s.add(Fraction(1, 2)));
    EXPECT_EQ(s.size(), 1u);
    EXPECT_FALSE(s.empty());
}

TEST(FractionSetTest, AddDuplicateReturnsFalse) {
    FractionSet s;
    s.add(Fraction(1, 2));
    EXPECT_FALSE(s.add(Fraction(1, 2)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(FractionSetTest, AddCanonicalDuplicateReturnsFalse) {
    FractionSet s;
    s.add(Fraction(1, 2));
    EXPECT_FALSE(s.add(Fraction(2, 4)));
    EXPECT_FALSE(s.add(Fraction(-1, -2)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(FractionSetTest, AddSeveralGrowsCapacity) {
    FractionSet s;
    for (int i = 1; i <= 20; ++i) EXPECT_TRUE(s.add(Fraction(i, 1)));
    EXPECT_EQ(s.size(), 20u);
    for (int i = 1; i <= 20; ++i) EXPECT_TRUE(s.contains(Fraction(i, 1)));
}

// ---------- 3. remove ----------

TEST(FractionSetTest, RemoveExistingReturnsTrue) {
    FractionSet s = make({Fraction(1), Fraction(2), Fraction(3)});
    EXPECT_TRUE(s.remove(Fraction(2)));
    EXPECT_EQ(s.size(), 2u);
    EXPECT_FALSE(s.contains(Fraction(2)));
    EXPECT_TRUE(s.contains(Fraction(1)));
    EXPECT_TRUE(s.contains(Fraction(3)));
}

TEST(FractionSetTest, RemoveMissingReturnsFalse) {
    FractionSet s = make({Fraction(1), Fraction(2)});
    EXPECT_FALSE(s.remove(Fraction(5)));
    EXPECT_EQ(s.size(), 2u);
}

TEST(FractionSetTest, RemoveFromEmpty) {
    FractionSet s;
    EXPECT_FALSE(s.remove(Fraction(1)));
    EXPECT_EQ(s.size(), 0u);
}

TEST(FractionSetTest, RemoveLastAndOnlyElement) {
    FractionSet s = make({Fraction(1, 2)});
    EXPECT_TRUE(s.remove(Fraction(1, 2)));
    EXPECT_TRUE(s.empty());
    EXPECT_TRUE(s.add(Fraction(1, 3)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(FractionSetTest, RemoveCanonicalForm) {
    FractionSet s = make({Fraction(1, 2)});
    EXPECT_TRUE(s.remove(Fraction(3, 6)));
    EXPECT_TRUE(s.empty());
}

TEST(FractionSetTest, RemoveSwapsWithLast) {
    FractionSet s = make({Fraction(1), Fraction(2), Fraction(3)});
    s.remove(Fraction(1));
    EXPECT_EQ(str(s), "{ 3, 2 }");
}

// ---------- 4. contains и operator() согласованы ----------

TEST(FractionSetTest, ContainsAndCallOperatorAgree) {
    FractionSet s = make({Fraction(1, 2), Fraction(1, 3)});
    Fraction probes[] = {Fraction(1, 2), Fraction(2, 4), Fraction(1, 3),
                         Fraction(1, 5), Fraction(0),    Fraction(-1, 2)};
    for (const Fraction& f : probes) EXPECT_EQ(s.contains(f), s(f));
    EXPECT_TRUE(s(Fraction(2, 4)));
    EXPECT_FALSE(s(Fraction(1, 5)));
}

// ---------- += и -= ----------

TEST(FractionSetTest, PlusEqualsAndMinusEquals) {
    FractionSet s;
    s += Fraction(1, 2);
    s += Fraction(1, 2);
    EXPECT_EQ(s.size(), 1u);
    s -= Fraction(1, 2);
    s -= Fraction(1, 2);
    EXPECT_TRUE(s.empty());
}

TEST(FractionSetTest, CompoundAssignmentChains) {
    FractionSet s;
    (s += Fraction(1)) += Fraction(2);
    EXPECT_EQ(s.size(), 2u);
    (s -= Fraction(1)) -= Fraction(2);
    EXPECT_TRUE(s.empty());
}

// ---------- 5. копия независима ----------

TEST(FractionSetTest, CopyConstructorIsIndependent) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b(a);
    EXPECT_EQ(a, b);
    b.add(Fraction(3));
    b.remove(Fraction(1));
    EXPECT_EQ(a.size(), 2u);
    EXPECT_TRUE(a.contains(Fraction(1)));
    EXPECT_FALSE(a.contains(Fraction(3)));
}

TEST(FractionSetTest, CopyOfEmptyIsUsable) {
    FractionSet a;
    FractionSet b(a);
    EXPECT_TRUE(b.empty());
    EXPECT_TRUE(b.add(Fraction(1)));
    EXPECT_TRUE(a.empty());
}

TEST(FractionSetTest, CopyAssignmentIsIndependent) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(7)});
    b = a;
    EXPECT_EQ(a, b);
    b.add(Fraction(9));
    EXPECT_FALSE(a.contains(Fraction(9)));
    EXPECT_EQ(a.size(), 2u);
}

TEST(FractionSetTest, CopyAssignmentFromEmpty) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet empty;
    a = empty;
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.add(Fraction(5)));
}

TEST(FractionSetTest, SelfCopyAssignment) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet& ref = a;
    a = ref;
    EXPECT_EQ(a.size(), 2u);
    EXPECT_TRUE(a.contains(Fraction(1)));
    EXPECT_TRUE(a.contains(Fraction(2)));
}

// ---------- 6. перемещение ----------

TEST(FractionSetTest, MoveConstructorLeavesSourceEmpty) {
    FractionSet a = make({Fraction(1), Fraction(2), Fraction(3)});
    FractionSet b(std::move(a));
    EXPECT_EQ(b.size(), 3u);
    EXPECT_TRUE(b.contains(Fraction(2)));
    EXPECT_EQ(a.size(), 0u);
    EXPECT_TRUE(a.empty());
    EXPECT_FALSE(a.contains(Fraction(1)));
    EXPECT_TRUE(a.add(Fraction(9)));
    EXPECT_EQ(a.size(), 1u);
}

TEST(FractionSetTest, MoveAssignmentLeavesSourceEmpty) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(7), Fraction(8), Fraction(9)});
    b = std::move(a);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_TRUE(b.contains(Fraction(1)));
    EXPECT_FALSE(b.contains(Fraction(7)));
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.add(Fraction(4)));
}

TEST(FractionSetTest, MoveFromEmpty) {
    FractionSet a;
    FractionSet b(std::move(a));
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(b.empty());
    EXPECT_TRUE(b.add(Fraction(1)));
}

TEST(FractionSetTest, SelfMoveAssignment) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet& ref = a;
    a = std::move(ref);
    EXPECT_EQ(a.size(), 2u);
    EXPECT_TRUE(a.contains(Fraction(1)));
}

// ---------- 7. |, &, - ----------

TEST(FractionSetTest, Union) {
    FractionSet a = make({Fraction(1), Fraction(2), Fraction(3)});
    FractionSet b = make({Fraction(3), Fraction(4)});
    FractionSet u = a | b;
    EXPECT_EQ(u.size(), 4u);
    EXPECT_EQ(u, make({Fraction(1), Fraction(2), Fraction(3), Fraction(4)}));
}

TEST(FractionSetTest, Intersection) {
    FractionSet a = make({Fraction(1), Fraction(2), Fraction(3)});
    FractionSet b = make({Fraction(3), Fraction(4), Fraction(2)});
    EXPECT_EQ(a & b, make({Fraction(2), Fraction(3)}));
}

TEST(FractionSetTest, Difference) {
    FractionSet a = make({Fraction(1), Fraction(2), Fraction(3)});
    FractionSet b = make({Fraction(3), Fraction(4)});
    EXPECT_EQ(a - b, make({Fraction(1), Fraction(2)}));
    EXPECT_EQ(b - a, make({Fraction(4)}));
}

TEST(FractionSetTest, OperationsDoNotModifyOperands) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(2), Fraction(3)});
    FractionSet a0(a), b0(b);
    (void)(a | b);
    (void)(a & b);
    (void)(a - b);
    EXPECT_EQ(a, a0);
    EXPECT_EQ(b, b0);
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(b.size(), 2u);
}

TEST(FractionSetTest, OperationsWithEmpty) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet e;
    EXPECT_EQ(a | e, a);
    EXPECT_EQ(e | a, a);
    EXPECT_TRUE((a & e).empty());
    EXPECT_EQ(a - e, a);
    EXPECT_TRUE((e - a).empty());
}

TEST(FractionSetTest, OperationsWithItself) {
    FractionSet a = make({Fraction(1, 2), Fraction(1, 3)});
    EXPECT_EQ(a | a, a);
    EXPECT_EQ(a & a, a);
    EXPECT_TRUE((a - a).empty());
}

TEST(FractionSetTest, OperationsRespectCanonicalForm) {
    FractionSet a = make({Fraction(1, 2), Fraction(1, 3)});
    FractionSet b = make({Fraction(2, 4), Fraction(1, 5)});
    EXPECT_EQ((a | b).size(), 3u);
    EXPECT_EQ(a & b, make({Fraction(1, 2)}));
    EXPECT_EQ(a - b, make({Fraction(1, 3)}));
}

TEST(FractionSetTest, DisjointSets) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(3), Fraction(4)});
    EXPECT_EQ((a | b).size(), 4u);
    EXPECT_TRUE((a & b).empty());
    EXPECT_EQ(a - b, a);
}

// ---------- 8. == и != ----------

TEST(FractionSetTest, EqualityIgnoresOrder) {
    FractionSet a = make({Fraction(1), Fraction(2), Fraction(3)});
    FractionSet b = make({Fraction(3), Fraction(1), Fraction(2)});
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(FractionSetTest, EqualityWithNonCanonicalInput) {
    FractionSet a = make({Fraction(1, 2), Fraction(1, 3)});
    FractionSet b = make({Fraction(2, 6), Fraction(2, 4)});
    EXPECT_TRUE(a == b);
}

TEST(FractionSetTest, InequalityDifferentSize) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(1)});
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a == b);
}

TEST(FractionSetTest, InequalitySameSizeDifferentElements) {
    FractionSet a = make({Fraction(1), Fraction(2)});
    FractionSet b = make({Fraction(1), Fraction(3)});
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a == b);
}

TEST(FractionSetTest, EmptySetsAreEqual) {
    FractionSet a, b;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(FractionSetTest, EqualityAndInequalityAreConsistent) {
    FractionSet sets[] = {FractionSet(), make({Fraction(1)}), make({Fraction(1), Fraction(2)}),
                          make({Fraction(2), Fraction(1)}), make({Fraction(3)})};
    for (const FractionSet& x : sets)
        for (const FractionSet& y : sets) EXPECT_NE(x == y, x != y);
}

// ---------- 9. вывод ----------

TEST(FractionSetTest, OutputEmpty) {
    EXPECT_EQ(str(FractionSet()), "{ }");
}

TEST(FractionSetTest, OutputSingle) {
    EXPECT_EQ(str(make({Fraction(1, 2)})), "{ 1/2 }");
}

TEST(FractionSetTest, OutputInStorageOrder) {
    FractionSet s = make({Fraction(1, 2), Fraction(3), Fraction(-2, 3)});
    EXPECT_EQ(str(s), "{ 1/2, 3, -2/3 }");
}

TEST(FractionSetTest, OutputChaining) {
    std::ostringstream os;
    os << make({Fraction(1)}) << ' ' << make({Fraction(2)});
    EXPECT_EQ(os.str(), "{ 1 } { 2 }");
}

// ---------- 10. stress ----------

TEST(FractionSetTest, StressThousandAdds) {
    FractionSet s;
    for (int i = 1; i <= 1000; ++i) EXPECT_TRUE(s.add(Fraction(i, 7)));
    EXPECT_EQ(s.size(), 1000u);

    // повторное добавление в другой записи ничего не меняет
    for (int i = 1; i <= 1000; ++i) EXPECT_FALSE(s.add(Fraction(2 * i, 14)));
    EXPECT_EQ(s.size(), 1000u);

    for (int i = 1; i <= 1000; ++i) EXPECT_TRUE(s.contains(Fraction(i, 7)));
}

TEST(FractionSetTest, StressNoDuplicates) {
    FractionSet s;
    for (int round = 0; round < 3; ++round)
        for (int i = 1; i <= 1000; ++i) s.add(Fraction(i % 500 + 1, 3));
    EXPECT_EQ(s.size(), s.size());
    EXPECT_EQ(s.size(), 500u);
}

TEST(FractionSetTest, StressAddRemove) {
    FractionSet s;
    for (int i = 1; i <= 1000; ++i) s.add(Fraction(i));
    for (int i = 1; i <= 1000; i += 2) EXPECT_TRUE(s.remove(Fraction(i)));
    EXPECT_EQ(s.size(), 500u);
    for (int i = 1; i <= 1000; ++i) EXPECT_EQ(s.contains(Fraction(i)), i % 2 == 0);
    for (int i = 2; i <= 1000; i += 2) s.remove(Fraction(i));
    EXPECT_TRUE(s.empty());
}

// ---------- граничные случаи ----------

TEST(FractionSetTest, AddAfterRemoveAll) {
    FractionSet s = make({Fraction(1), Fraction(2), Fraction(3)});
    s.remove(Fraction(1));
    s.remove(Fraction(2));
    s.remove(Fraction(3));
    EXPECT_TRUE(s.empty());
    EXPECT_TRUE(s.add(Fraction(1)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(FractionSetTest, ZeroIsOrdinaryElement) {
    FractionSet s;
    EXPECT_TRUE(s.add(Fraction(0, 5)));
    EXPECT_FALSE(s.add(Fraction(0, -3)));
    EXPECT_TRUE(s.contains(Fraction(0)));
    FractionSet t;
    t.add(Fraction(1));
    EXPECT_FALSE(t.contains(Fraction(0)));
}