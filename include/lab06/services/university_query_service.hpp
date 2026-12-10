#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "repositories/university_repository.hpp"
class StudentCriterion;
class UniversityQueryService {
   private:
    const UniversityRepository& repository_;

   public:
    explicit UniversityQueryService(const UniversityRepository& repository)
        : repository_(repository) {
    }

    const Student* find_student(int id) const;

    const Course* find_course(int id) const;

    const Enrollment* find_enrollment(int student_id, int course_id) const;

    std::vector<const Student*> students() const;
    std::vector<const Course*> courses() const;
    std::vector<const Enrollment*> enrollments() const;

    std::optional<double> average_grade(int student_id) const;

    std::vector<const Student*> top_students(std::size_t n) const;
    std::vector<const Student*> find_students(const StudentCriterion& criterion) const;

    std::size_t count_students(const StudentCriterion& criterion) const;
};