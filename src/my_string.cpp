#include "lab2/my_string.hpp"

#include <algorithm>
#include <cstring>
#include <utility>

String::String() : size_(0), capacity_(1), data_(new char[capacity_ + 1]) {
    data_[0] = '\0';
}

String::String(const char* str)
    : size_(std::strlen(str)), capacity_(std::strlen(str)), data_(new char[capacity_ + 1]) {
    for (std::size_t i = 0; i < size_; i++) {
        data_[i] = str[i];
    }
    data_[size_] = '\0';
}

String::~String() {
    delete[] data_;
}

String::String(const String& other)
    : size_(other.size_), capacity_(other.capacity_), data_(new char[other.capacity_ + 1]) {
    for (std::size_t i = 0; i < size_; i++) {
        data_[i] = other.data_[i];
    }
    data_[size_] = '\0';
}

void String::swap(String& other) noexcept {
    std::swap(other.size_, size_);
    std::swap(other.capacity_, capacity_);
    std::swap(other.data_, data_);
}

String::String(String&& other) noexcept
    : size_(other.size_), capacity_(other.capacity_), data_(other.data_) {
    other.size_ = 0;
    other.capacity_ = 0;
    other.data_ = nullptr;
}

String& String::operator=(String other) {
    swap(other);
    return *this;
}

void String::append(const char* str) {
    std::size_t len = std::strlen(str);

    if (size_ + len <= capacity_) {
        for (std::size_t i = 0; i < len; i++) {
            data_[i + size_] = str[i];
        }
        data_[size_ + len] = '\0';
        size_ += len;
    } else {
        capacity_ = std::max(size_ + len, capacity_ * 2);
        char* new_data = new char[capacity_ + 1];

        for (std::size_t i = 0; i < size_; i++) {
            new_data[i] = data_[i];
        }
        for (std::size_t i = 0; i < len; i++) {
            new_data[i + size_] = str[i];
        }
        new_data[size_ + len] = '\0';
        size_ += len;
        delete[] data_;
        data_ = new_data;
    }
}

void String::print(std::ostream& os) const {
    os << data_;
}

std::size_t String::find(const char* str) const {
    std::size_t len = std::strlen(str);
    if (len == 0) {
        return 0;
    }
    if (len > size_) {
        return npos;
    }
    for (std::size_t i = 0; i <= size_ - len; i++) {
        std::size_t k = 0;
        while (k < len && data_[i + k] == str[k]) {
            k++;
        }
        if (k == len) {
            return i;
        }
    }
    return npos;
}

String String::wrap(std::size_t width) const {
    String result;
    std::size_t line_len = 0;
    std::size_t i = 0;

    while (i < size_) {
        while (i < size_ && data_[i] == ' ') {
            i++;
        }
        if (i >= size_) {
            break;
        }

        std::size_t start = i;
        while (i < size_ && data_[i] != ' ') {
            i++;
        }
        std::size_t len = i - start;

        char* word = new char[len + 1];
        for (std::size_t k = 0; k < len; k++) {
            word[k] = data_[start + k];
        }
        word[len] = '\0';

        if (line_len == 0) {
            result.append(word);
            line_len = len;
        } else if (line_len + 1 + len <= width) {
            result.append(" ");
            result.append(word);
            line_len += 1 + len;
        } else {
            result.append("\n");
            result.append(word);
            line_len = len;
        }

        delete[] word;
    }

    return result;
}