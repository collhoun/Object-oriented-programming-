#include "lab03/fraction_set.hpp"

FractionSet::FractionSet() : size_(0), capacity_(0), data_(nullptr) {
}

FractionSet::FractionSet(const FractionSet& other)
    : size_(other.size_), capacity_(other.size_), data_(nullptr) {
    if (size_ != 0) {
        data_ = new Fraction[capacity_];
        for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }
}

void FractionSet::swap(FractionSet& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(data_, other.data_);
}

FractionSet::FractionSet(FractionSet&& other) noexcept : size_(0), capacity_(0), data_(nullptr) {
    swap(other);
}

FractionSet& FractionSet::operator=(const FractionSet& other) {
    if (this != &other) {
        FractionSet tmp(other);
        swap(tmp);
    }
    return *this;
}

FractionSet& FractionSet::operator=(FractionSet&& other) noexcept {
    if (this != &other) {
        FractionSet tmp(std::move(other));
        swap(tmp);
    }
    return *this;
}

FractionSet::~FractionSet() {
    delete[] data_;
}

std::size_t FractionSet::indexOf(const Fraction& fraction) const {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == fraction)
            return i;
    }
    return size_;
}

void FractionSet::grow() {
    std::size_t new_capacity = (capacity_ == 0) ? 4 : capacity_ * 2;
    Fraction* new_data = new Fraction[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) new_data[i] = data_[i];
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

bool FractionSet::add(const Fraction& fraction) {
    if (indexOf(fraction) != size_)
        return false;
    if (size_ == capacity_)
        grow();
    data_[size_++] = fraction;
    return true;
}
bool FractionSet::remove(const Fraction& fraction) {
    std::size_t index = indexOf(fraction);
    if (index == size_)
        return false;
    data_[index] = data_[size_ - 1];
    size_--;
    return true;
}
bool FractionSet::contains(const Fraction& fraction) const {
    std::size_t index = indexOf(fraction);
    if (index == size_)
        return false;
    return true;
}
bool FractionSet::operator()(const Fraction& fraction) const {
    return contains(fraction);
}
std::size_t FractionSet::size() const {
    return size_;
}
bool FractionSet::empty() const {
    return size_ == 0;
}

FractionSet& FractionSet::operator+=(const Fraction& fraction) {
    add(fraction);
    return *this;
}
FractionSet& FractionSet::operator-=(const Fraction& fraction) {
    remove(fraction);
    return *this;
}
FractionSet FractionSet::operator|(const FractionSet& fractionset) const {
    FractionSet result(*this);
    for (std::size_t i = 0; i < fractionset.size_; ++i) result.add(fractionset.data_[i]);
    return result;
}
FractionSet FractionSet::operator&(const FractionSet& other) const {
    FractionSet result;
    for (std::size_t i = 0; i < size_; ++i) {
        if (other.contains(data_[i]))
            result.add(data_[i]);
    }
    return result;
}
FractionSet FractionSet::operator-(const FractionSet& other) const {
    FractionSet result;
    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i]))
            result.add(data_[i]);
    }
    return result;
}
bool FractionSet::operator==(const FractionSet& other) const {
    if (size_ != other.size_)
        return false;
    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i]))
            return false;
    }
    return true;
}
bool FractionSet::operator!=(const FractionSet& other) const {
    return !(*this == other);
}
std::ostream& operator<<(std::ostream& stream, const FractionSet& set) {
    stream << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i) {
        if (i > 0)
            stream << ", ";
        stream << set.data_[i];
    }
    stream << " }";
    return stream;
}