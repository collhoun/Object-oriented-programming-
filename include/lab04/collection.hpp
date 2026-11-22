#pragma once

#include <cstddef>

#include "figures.hpp"

class FigureCollection {
   private:
    DimensionFigure** data_{nullptr};
    std::size_t size_{0};
    std::size_t capacity_{0};

    void reserve(std::size_t new_capacity);

   public:
    FigureCollection() = default;
    ~FigureCollection();

    FigureCollection(const FigureCollection& other);
    FigureCollection& operator=(const FigureCollection& other);

    FigureCollection(FigureCollection&& other) noexcept;
    FigureCollection& operator=(FigureCollection&& other) noexcept;
    void add(DimensionFigure* figure);
    void remove(std::size_t index);
    void clear() noexcept;
    DimensionFigure& at(std::size_t index);
    const DimensionFigure& at(std::size_t index) const;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    double total_metric() const;
    void swap(FigureCollection& other) noexcept;
};