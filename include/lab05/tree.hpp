#pragma once

#include <cstddef>
#include <memory>

#include "lab05/criteria.hpp"
#include "lab05/selection.hpp"

struct Node;

class Tree {
   public:
    Tree();
    ~Tree();

    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;

    bool insert(const Fraction& value);
    Selection::Entry find(const Fraction& key) const;
    bool erase(const Fraction& key);

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;

    Selection select(const Criterion& criterion) const;
    Selection inOrder(bool reverse = false) const;

   private:
    std::unique_ptr<Node>& findLink(const Fraction& key);
    static std::size_t nodeHeight(const Node* node) noexcept;
    static void collect(const Node* node, const Criterion* criterion, bool reverse,
                        Selection& result);

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};