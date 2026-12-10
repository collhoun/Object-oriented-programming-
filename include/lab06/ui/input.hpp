#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
T read(const std::string& prompt) {
    std::cout << prompt;

    T value{};

    if (!(std::cin >> value)) {
        throw std::runtime_error("Invalid input");
    }

    return value;
}