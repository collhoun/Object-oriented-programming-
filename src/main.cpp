#include <iostream>
#include <utility>

#include "lab03/fraction_set.hpp"

int main() {
    // 1. Канонизация дробей
    std::cout << "== Fraction ==\n";
    std::cout << "2/4   -> " << Fraction(2, 4) << '\n';    // 1/2
    std::cout << "1/-2  -> " << Fraction(1, -2) << '\n';   // -1/2
    std::cout << "-3/-6 -> " << Fraction(-3, -6) << '\n';  // 1/2
    std::cout << "0/-5  -> " << Fraction(0, -5) << '\n';   // 0
    std::cout << "6/3   -> " << Fraction(6, 3) << '\n';    // 2
    std::cout << "2/4 == 1/2: " << (Fraction(2, 4) == Fraction(1, 2)) << '\n';

    // 2. Добавление и удаление
    std::cout << "\n== add / remove ==\n";
    FractionSet a;
    std::cout << "пустое: " << a << ", empty = " << a.empty() << '\n';
    std::cout << "add 1/2: " << a.add(Fraction(1, 2)) << '\n';  // 1
    std::cout << "add 2/4: " << a.add(Fraction(2, 4)) << '\n';  // 0, дубликат
    a += Fraction(1, 3);
    a += Fraction(3);
    (a += Fraction(-2, 5)) += Fraction(7, 8);  // цепочка
    std::cout << "a = " << a << ", size = " << a.size() << '\n';

    std::cout << "remove 1/3: " << a.remove(Fraction(1, 3)) << '\n';  // 1
    std::cout << "remove 1/3: " << a.remove(Fraction(1, 3)) << '\n';  // 0
    a -= Fraction(3);
    std::cout << "a = " << a << ", size = " << a.size() << '\n';

    // 3. Принадлежность
    std::cout << "\n== contains / operator() ==\n";
    std::cout << "contains 1/2: " << a.contains(Fraction(1, 2)) << '\n';
    std::cout << "a(4/8):       " << a(Fraction(4, 8)) << '\n';
    std::cout << "a(1/7):       " << a(Fraction(1, 7)) << '\n';

    // 4. Операции над множествами
    std::cout << "\n== | & - == ==\n";
    FractionSet b;
    b += Fraction(1, 2);
    b += Fraction(5, 6);
    b += Fraction(-2, 5);
    std::cout << "a = " << a << '\n';
    std::cout << "b = " << b << '\n';
    std::cout << "a | b = " << (a | b) << '\n';
    std::cout << "a & b = " << (a & b) << '\n';
    std::cout << "a - b = " << (a - b) << '\n';
    std::cout << "b - a = " << (b - a) << '\n';
    std::cout << "a == b: " << (a == b) << ", a != b: " << (a != b) << '\n';

    // порядок хранения не важен
    FractionSet c, d;
    c += Fraction(1, 2);
    c += Fraction(1, 3);
    d += Fraction(2, 6);
    d += Fraction(2, 4);
    std::cout << "c = " << c << ", d = " << d << ", c == d: " << (c == d) << '\n';

    // 5. Копирование и перемещение
    std::cout << "\n== copy / move ==\n";
    FractionSet copy(a);
    copy += Fraction(9, 10);
    std::cout << "a    = " << a << '\n';     // не изменилось
    std::cout << "copy = " << copy << '\n';  // с новым элементом

    FractionSet assigned;
    assigned = b;
    assigned -= Fraction(5, 6);
    std::cout << "b        = " << b << '\n';
    std::cout << "assigned = " << assigned << '\n';

    FractionSet moved(std::move(copy));
    std::cout << "moved = " << moved << '\n';
    std::cout << "copy после move: " << copy << ", empty = " << copy.empty() << '\n';
    copy += Fraction(1, 4);  // источник остался рабочим
    std::cout << "copy после add:  " << copy << '\n';

    FractionSet target;
    target = std::move(moved);
    std::cout << "target = " << target << ", moved empty = " << moved.empty() << '\n';

    // самоприсваивание
    FractionSet& self = target;
    target = self;
    std::cout << "после самоприсваивания: " << target << '\n';

    // 6. Рост capacity
    std::cout << "\n== stress ==\n";
    FractionSet big;
    for (int i = 1; i <= 1000; ++i) {
        big += Fraction(i, 7);
        big += Fraction(2 * i, 14);  // тот же элемент в другой записи
    }
    std::cout << "size после 2000 add: " << big.size() << '\n';  // 1000

    return 0;
}