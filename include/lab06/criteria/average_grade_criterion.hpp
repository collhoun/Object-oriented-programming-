#pragma once

#include "criteria/student_criterion.hpp"
#include "services/university_query_service.hpp"

class AverageGradeCriterion final : public StudentCriterion {
   private:
    double min_grade_;

   public:
    explicit AverageGradeCriterion(double min_grade) : min_grade_(min_grade) {
    }

    bool matches(const Student& student, const UniversityQueryService& query) const override {
        auto average = query.average_grade(student.id());

        return average.has_value() && average.value() >= min_grade_;
    }
};