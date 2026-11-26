#pragma once

#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

class Fraction;

class Selection {
   public:
    using Entry = std::weak_ptr<const Fraction>;

    Selection() = default;
    ~Selection() = default;

    Selection(const Selection& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ != 0) {
            data_ = std::make_unique<Entry[]>(capacity_);
        }
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Selection& operator=(const Selection& other) {
        if (this != &other) {
            Selection copy(other);
            *this = std::move(copy);
        }
        return *this;
    }

    Selection(Selection&& other) noexcept
        : data_(std::move(other.data_)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {
    }

    Selection& operator=(Selection&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    std::size_t size() const {
        return size_;
    }
    std::size_t capacity() const {
        return capacity_;
    }
    bool empty() const {
        return size_ == 0;
    }

    Entry operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Selection index out of range");
        }
        return data_[index];
    }

   private:
    friend class Tree;

    void append(Entry entry) {
        if (size_ == capacity_) {
            if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
                throw std::length_error("Selection capacity overflow");
            }

            std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
            std::unique_ptr<Selection::Entry[]> newData = std::make_unique<Entry[]>(newCapacity);
            for (std::size_t i = 0; i < size_; ++i) {
                newData[i] = std::move(data_[i]);
            }
            data_ = std::move(newData);
            capacity_ = newCapacity;
        }

        data_[size_] = std::move(entry);
        ++size_;
    }

    std::unique_ptr<Entry[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};