#include "lab05/tree.hpp"

#include <algorithm>
#include <utility>

#include "lab05/node.hpp"

Tree::Tree() = default;
Tree::~Tree() = default;

Tree::Tree(Tree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {
}

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

std::unique_ptr<Node>& Tree::findLink(const Fraction& key) {
    std::unique_ptr<Node>* link = &root_;

    while (*link) {
        Fraction& current = *(*link)->value_;
        if (key < current) {
            link = &(*link)->left;
        } else if (current < key) {
            link = &(*link)->right;
        } else {
            break;
        }
    }

    return *link;
}

bool Tree::insert(const Fraction& value) {
    std::unique_ptr<Node>& link = findLink(value);
    if (link) {
        return false;
    }

    auto record = std::make_shared<Fraction>(value);
    link = std::make_unique<Node>(record);
    ++size_;
    return true;
}

Selection::Entry Tree::find(const Fraction& key) const {
    const Node* node = root_.get();

    while (node) {
        const Fraction& current = *node->value_;
        if (key < current) {
            node = node->left.get();
        } else if (current < key) {
            node = node->right.get();
        } else {
            return node->value_;
        }
    }

    return {};
}

bool Tree::erase(const Fraction& key) {
    auto& link = findLink(key);
    if (!link) {
        return false;
    }

    if (link->left && link->right) {
        auto* successorLink = &link->right;
        while ((*successorLink)->left) {
            successorLink = &(*successorLink)->left;
        }

        auto successor = std::move(*successorLink);
        link->value_ = std::move(successor->value_);
        *successorLink = std::move(successor->right);
    } else {
        auto removed = std::move(link);
        link = removed->left ? std::move(removed->left) : std::move(removed->right);
    }

    --size_;
    return true;
}

std::size_t Tree::size() const noexcept {
    return size_;
}

std::size_t Tree::height() const noexcept {
    return nodeHeight(root_.get());
}

std::size_t Tree::nodeHeight(const Node* node) noexcept {
    if (!node) {
        return 0;
    }

    return 1 + std::max(nodeHeight(node->left.get()), nodeHeight(node->right.get()));
}

Selection Tree::select(const Criterion& criterion) const {
    Selection result;
    collect(root_.get(), &criterion, false, result);
    return result;
}

Selection Tree::inOrder(bool reverse) const {
    Selection result;
    collect(root_.get(), nullptr, reverse, result);
    return result;
}

void Tree::collect(const Node* node, const Criterion* criterion, bool reverse, Selection& result) {
    if (!node) {
        return;
    }

    const Node* first = reverse ? node->right.get() : node->left.get();
    const Node* second = reverse ? node->left.get() : node->right.get();

    collect(first, criterion, reverse, result);
    if (!criterion || criterion->matches(*node->value_)) {
        result.append(node->value_);
    }
    collect(second, criterion, reverse, result);
}