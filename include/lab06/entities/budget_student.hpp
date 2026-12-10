#pragma once
#include "student.hpp"

class BudgetStudent final : public Student {
   public:
    using Student::Student;

    int tuition_fee() const noexcept override {
        return 0;
    }
    bool is_eligible_for_scholarship(bool has_good_academic_standing) const noexcept override {
        return has_good_academic_standing;
    }
};