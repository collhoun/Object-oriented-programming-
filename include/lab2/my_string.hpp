#pragma once
#include <cstddef>
#include <iostream>
class String {
    std::size_t size_;
    std::size_t capacity_;
    char* data_;

   public:
    static constexpr std::size_t npos =
        static_cast<std::size_t>(-1);  // для find если не найдем позицию
    String();

    explicit String(const char* str);
    String(const String& other);        // копирование
    String(String&& other) noexcept;    // перемещение
    String& operator=(String other);    // присваивание (copy-and-swap!)
    void swap(String& other) noexcept;  // понадобится для operator=

    ~String();

    void append(const char* str);

    void print(std::ostream& os) const;

    std::size_t find(const char* str) const;

    std::size_t size() const {
        return size_;
    }
    std::size_t capacity() const {
        return capacity_;
    }

    String wrap(size_t width) const;
};