#include "lab05/tree.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace {

void insertAll(Tree& tree, std::initializer_list<Fraction> fractions) {
    for (const auto& fraction : fractions) {
        ASSERT_TRUE(tree.insert(fraction));
    }
}

void expectFractions(const Selection& selection, std::initializer_list<Fraction> expected) {
    ASSERT_EQ(selection.size(), expected.size());

    std::size_t index = 0;
    for (const auto& expectedFraction : expected) {
        SCOPED_TRACE(index);
        const auto actual = selection[index].lock();
        ASSERT_TRUE(actual);
        EXPECT_EQ(*actual, expectedFraction);
        ++index;
    }
}

void expectEmptyReference(const Selection::Entry& reference) {
    const Selection::Entry empty;
    EXPECT_FALSE(reference.owner_before(empty));
    EXPECT_FALSE(empty.owner_before(reference));
    EXPECT_FALSE(reference.lock());
}

}  // namespace

TEST(TreeTest, InsertsAndRejectsEquivalentKey) {
    Tree tree;
    EXPECT_EQ(tree.size(), 0u);
    ASSERT_TRUE(tree.insert(Fraction(1, 2)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.insert(Fraction(2, 4)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(TreeTest, FindsStoredObjectByEquivalentKey) {
    Tree tree;
    ASSERT_TRUE(tree.insert(Fraction(1, 2)));

    const auto found = tree.find(Fraction(2, 4)).lock();
    ASSERT_TRUE(found);
    EXPECT_EQ(*found, Fraction(1, 2));

    const auto stored = tree.inOrder()[0].lock();
    ASSERT_TRUE(stored);
    EXPECT_EQ(found.get(), stored.get());
}

TEST(TreeTest, FindReturnsEmptyForMissingAndErasedKeys) {
    Tree tree;
    ASSERT_TRUE(tree.insert(Fraction(1, 2)));

    expectEmptyReference(tree.find(Fraction(1, 3)));
    ASSERT_TRUE(tree.erase(Fraction(2, 4)));
    expectEmptyReference(tree.find(Fraction(1, 2)));
}

TEST(TreeTest, HeightOfEmptyTreeLeafAndSeveralLevels) {
    Tree tree;
    EXPECT_EQ(tree.height(), 0u);
    ASSERT_TRUE(tree.insert(Fraction(1, 2)));
    EXPECT_EQ(tree.height(), 1u);

    insertAll(tree, {{1, 4}, {3, 4}, {1, 8}});
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, TraversalsAreSortedInBothDirections) {
    Tree tree;
    insertAll(tree, {{1, 2}, {-1, 3}, {3, 4}, {1, 4}});

    expectFractions(tree.inOrder(), {{-1, 3}, {1, 4}, {1, 2}, {3, 4}});
    expectFractions(tree.inOrder(true), {{3, 4}, {1, 2}, {1, 4}, {-1, 3}});
}

TEST(TreeTest, ErasesLeaf) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}, {3, 4}});

    ASSERT_TRUE(tree.erase(Fraction(1, 4)));
    EXPECT_EQ(tree.size(), 2u);
    expectFractions(tree.inOrder(), {{1, 2}, {3, 4}});
}

TEST(TreeTest, ErasesRootWithOneChild) {
    Tree tree;
    insertAll(tree, {{1, 2}, {3, 4}});

    ASSERT_TRUE(tree.erase(Fraction(1, 2)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    expectFractions(tree.inOrder(), {{3, 4}});
}

TEST(TreeTest, ErasesNodeWithTwoChildrenAndPreservesSuccessor) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}, {3, 4}, {5, 8}, {2, 3}});

    const auto removed = tree.find(Fraction(1, 2));
    const auto successor = tree.find(Fraction(5, 8));

    ASSERT_TRUE(tree.erase(Fraction(1, 2)));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_TRUE(removed.expired());

    const auto previousSuccessor = successor.lock();
    const auto currentSuccessor = tree.find(Fraction(5, 8)).lock();
    ASSERT_TRUE(previousSuccessor);
    ASSERT_TRUE(currentSuccessor);
    EXPECT_EQ(previousSuccessor.get(), currentSuccessor.get());
    expectFractions(tree.inOrder(), {{1, 4}, {5, 8}, {2, 3}, {3, 4}});
}

TEST(TreeTest, ErasingMissingKeyLeavesTreeIntact) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}});

    EXPECT_FALSE(tree.erase(Fraction(3, 4)));
    EXPECT_EQ(tree.size(), 2u);
    expectFractions(tree.inOrder(), {{1, 4}, {1, 2}});
}

TEST(TreeTest, RangeIncludesLowerAndExcludesUpperBound) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}, {3, 4}, {1, 3}, {2, 3}, {5, 6}});

    const FractionRange range(Fraction(1, 3), Fraction(3, 4));
    expectFractions(tree.select(range), {{1, 3}, {1, 2}, {2, 3}});
}

TEST(TreeTest, SupportsDifferentCriteriaAndEmptySelections) {
    Tree tree;
    const AllFractions all;
    const FractionRange noMatches(Fraction(2), Fraction(3));

    EXPECT_TRUE(tree.select(all).empty());
    EXPECT_TRUE(tree.inOrder().empty());

    insertAll(tree, {{1, 2}, {3, 4}});
    EXPECT_TRUE(tree.select(noMatches).empty());
    expectFractions(tree.select(all), {{1, 2}, {3, 4}});
}

TEST(TreeTest, SelectionDoesNotModifyTheTree) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}, {3, 4}});

    const auto before = tree.inOrder();
    const auto sizeBefore = tree.size();
    const auto heightBefore = tree.height();

    const FractionRange range(Fraction(1, 2), Fraction(3, 4));
    expectFractions(tree.select(range), {{1, 2}});

    EXPECT_EQ(tree.size(), sizeBefore);
    EXPECT_EQ(tree.height(), heightBefore);
    const auto after = tree.inOrder();
    ASSERT_EQ(after.size(), before.size());
    for (std::size_t i = 0; i < before.size(); ++i) {
        EXPECT_EQ(after[i].lock(), before[i].lock());
    }
}

TEST(SelectionTest, CopiesAndMovesArrayAndKeepsWeakReferences) {
    Tree tree;
    insertAll(tree, {{1, 2}, {1, 4}, {3, 4}});

    const Selection original = tree.inOrder();
    Selection copied(original);
    Selection copyAssigned;
    copyAssigned = original;

    Selection moved(std::move(copied));
    EXPECT_TRUE(copied.empty());
    EXPECT_EQ(copied.capacity(), 0u);

    Selection moveAssigned;
    moveAssigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);

    expectFractions(original, {{1, 4}, {1, 2}, {3, 4}});
    expectFractions(copyAssigned, {{1, 4}, {1, 2}, {3, 4}});
    expectFractions(moveAssigned, {{1, 4}, {1, 2}, {3, 4}});
    EXPECT_EQ(original.capacity(), 4u);
    EXPECT_THROW(original[3], std::out_of_range);

    ASSERT_TRUE(tree.erase(Fraction(1, 2)));
    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copyAssigned.size(), 3u);
    EXPECT_EQ(moveAssigned.size(), 3u);
    EXPECT_TRUE(original[1].expired());
    EXPECT_TRUE(copyAssigned[1].expired());
    EXPECT_TRUE(moveAssigned[1].expired());
}

TEST(TreeTest, MovesTreeAndEmptiesSource) {
    Tree source;
    insertAll(source, {{1, 2}, {1, 4}});
    const auto reference = source.find(Fraction(1, 2));

    Tree moved(std::move(source));
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.height(), 0u);
    expectFractions(moved.inOrder(), {{1, 4}, {1, 2}});

    Tree target;
    ASSERT_TRUE(target.insert(Fraction(7, 8)));
    const auto oldTargetRecord = target.find(Fraction(7, 8));
    target = std::move(moved);

    EXPECT_EQ(moved.size(), 0u);
    EXPECT_EQ(moved.height(), 0u);
    EXPECT_TRUE(oldTargetRecord.expired());
    EXPECT_FALSE(reference.expired());
    expectFractions(target.inOrder(), {{1, 4}, {1, 2}});
}

TEST(TreeTest, LiveCountTracksErasureAndDestruction) {
    ASSERT_EQ(Fraction::liveCount(), 0);
    Selection outsideTree;

    {
        Tree tree;
        insertAll(tree, {{1, 2}, {1, 4}, {3, 4}});
        outsideTree = tree.inOrder();
        ASSERT_EQ(Fraction::liveCount(), 3);

        ASSERT_TRUE(tree.erase(Fraction(1, 2)));
        EXPECT_EQ(Fraction::liveCount(), 2);
    }

    EXPECT_EQ(Fraction::liveCount(), 0);
    ASSERT_EQ(outsideTree.size(), 3u);
    for (std::size_t i = 0; i < outsideTree.size(); ++i) {
        EXPECT_TRUE(outsideTree[i].expired());
    }
}