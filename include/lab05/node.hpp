#pragma once
#include <memory>

#include "lab05/payload.hpp"

struct Node {
    std::shared_ptr<Fraction> value_;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(std::shared_ptr<Fraction> value) : value_(std::move(value)) {
    }
};
