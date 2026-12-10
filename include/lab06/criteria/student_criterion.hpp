#pragma once

#include "entities/student.hpp"

class UniversityQueryService;

class StudentCriterion {
   public:
    virtual ~StudentCriterion() = default;

    virtual bool matches(const Student& student, const UniversityQueryService& query) const = 0;
};