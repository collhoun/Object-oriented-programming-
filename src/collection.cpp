#include <cassert>
#include <utility>

#include "lab04/collection.hpp"

FigureCollection::~FigureCollection() {
    clear();
    delete[] data_;
}

FigureCollection::FigureCollection(const FigureCollection& other) : FigureCollection() {
    reserve(other.size_);

    for (; size_ < other.size_; ++size_) {
        data_[size_] = other.data_[size_]->clone();
    }
}

FigureCollection& FigureCollection::operator=(const FigureCollection& other) {
    if (this != &other) {
        FigureCollection copy(other);
        swap(copy);
    }

    return *this;
}

FigureCollection::FigureCollection(FigureCollection&& other) noexcept : FigureCollection() {
    swap(other);
}

FigureCollection& FigureCollection::operator=(FigureCollection&& other) noexcept {
    if (this != &other) {
        FigureCollection moved(std::move(other));
        swap(moved);
    }

    return *this;
}

void FigureCollection::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }

    DimensionFigure** newData = new DimensionFigure* [new_capacity] {};

    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }

    delete[] data_;

    data_ = newData;
    capacity_ = new_capacity;
}

void FigureCollection::add(DimensionFigure* figure) {
    if (figure == nullptr) {
        return;
    }

    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == figure) {
            return;
        }
    }

    if (size_ == capacity_) {
        const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;

        reserve(new_capacity);
    }

    data_[size_] = figure;
    ++size_;
}

void FigureCollection::remove(std::size_t index) {
    if (index >= size_) {
        return;
    }

    delete data_[index];

    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }

    --size_;
    data_[size_] = nullptr;
}

void FigureCollection::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
        data_[i] = nullptr;
    }

    size_ = 0;
}

DimensionFigure& FigureCollection::at(std::size_t index) {
    return *data_[index];
}

const DimensionFigure& FigureCollection::at(std::size_t index) const {
    return *data_[index];
}

std::size_t FigureCollection::size() const noexcept {
    return size_;
}

std::size_t FigureCollection::capacity() const noexcept {
    return capacity_;
}

bool FigureCollection::empty() const noexcept {
    return size_ == 0;
}

double FigureCollection::total_metric() const {
    double total = 0.0;

    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }

    return total;
}

void FigureCollection::swap(FigureCollection& other) noexcept {
    using std::swap;

    swap(data_, other.data_);
    swap(size_, other.size_);
    swap(capacity_, other.capacity_);
}