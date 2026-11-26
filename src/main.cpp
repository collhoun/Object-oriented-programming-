#include <cstddef>
#include <iostream>

#include "lab05/tree.hpp"

void printSelection(const Selection& selection) {
    std::cout << selection.size() << '\n';

    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (const auto fraction = selection[i].lock()) {
            std::cout << *fraction << '\n';
        } else {
            std::cout << "[expired]\n";
        }
    }
}

int main() {
    Tree tree;
    const Fraction fractions[] = {Fraction(1, 2), Fraction(1, 4), Fraction(3, 4),
                                  Fraction(1, 3), Fraction(2, 3), Fraction(5, 6)};

    for (const auto& fraction : fractions) {
        tree.insert(fraction);
    }

    std::cout << "In-order traversal\n";
    printSelection(tree.inOrder());

    const FractionRange range(Fraction(1, 3), Fraction(3, 4));
    const Selection selected = tree.select(range);
    std::cout << "\nSelection [1/3, 3/4)\n";
    printSelection(selected);

    tree.erase(Fraction(1, 2));
    std::cout << "\nSame selection after erasing 1/2\n";
    printSelection(selected);
}