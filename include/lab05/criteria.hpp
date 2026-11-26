#pragma once

#include "lab05/payload.hpp"

class Criterion {
   public:
    virtual ~Criterion() = default;
    virtual bool matches(const Fraction& value) const = 0;
};

class FractionRange final : public Criterion {
   public:
    FractionRange(const Fraction& lo, const Fraction& hi) : lo_(lo), hi_(hi) {
    }

    bool matches(const Fraction& value) const override {
        return !(value < lo_) && value < hi_;
    }

   private:
    Fraction lo_;
    Fraction hi_;
};

class AllFractions final : public Criterion {
   public:
    bool matches(const Fraction&) const override {
        return true;
    }
};