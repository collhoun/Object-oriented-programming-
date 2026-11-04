#pragma once
#include <cstddef>
#include <iostream>

#include "fraction.hpp"
class FractionSet {
    std::size_t size_;
    std::size_t capacity_;
    Fraction* data_;
    void swap(FractionSet& other) noexcept;
    void grow();
    std::size_t indexOf(const Fraction&) const;  // size_, если не найден

   public:
    FractionSet();
    FractionSet(const FractionSet&);
    FractionSet(FractionSet&&) noexcept;
    FractionSet& operator=(const FractionSet&);
    FractionSet& operator=(FractionSet&&) noexcept;
    ~FractionSet();
    bool add(const Fraction&);     // true — множество изменилось
    bool remove(const Fraction&);  // true — элемент был и удалён
    bool contains(const Fraction&) const;
    bool operator()(const Fraction&) const;  // принадлежность
    std::size_t size() const;                // количество элементов
    bool empty() const;                      // size() == 0
    FractionSet& operator+=(const Fraction&);
    FractionSet& operator-=(const Fraction&);
    FractionSet operator|(const FractionSet&) const;  // объединение
    FractionSet operator&(const FractionSet&) const;  // пересечение
    FractionSet operator-(const FractionSet&) const;  // разность
    bool operator==(const FractionSet&) const;
    bool operator!=(const FractionSet&) const;
    friend std::ostream& operator<<(std::ostream&, const FractionSet&);
};