#pragma once

#include "criteria/student_criterion.hpp"
#include "services/university_query_service.hpp"

class CourseCriterion final : public StudentCriterion {
   private:
    int course_id_;

   public:
    explicit CourseCriterion(int course_id) : course_id_(course_id) {
    }

    bool matches(const Student& student, const UniversityQueryService& query) const override {
        return query.find_enrollment(student.id(), course_id_) != nullptr;
    }
};