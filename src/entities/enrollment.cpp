#include "lab06/entities/enrollment.hpp"

#include <stdexcept>

Enrollment::Enrollment(int student_id, int course_id, Grade grade)
    : student_id_(student_id), course_id_(course_id), grade_(grade) {
    validate_id(student_id_);
    validate_id(course_id_);
    validate_grade(grade_);
}

void Enrollment::validate_id(int id) {
    if (id <= 0) {
        throw std::invalid_argument("ID must be positive");
    }
}

void Enrollment::validate_grade(Grade grade) {
    switch (grade) {
        case Grade::NotGraded:
        case Grade::Unsatisfactory:
        case Grade::Satisfactory:
        case Grade::Good:
        case Grade::Excellent:
            return;
    }

    throw std::invalid_argument("Invalid grade");
}

void Enrollment::set_grade(Grade grade) {
    validate_grade(grade);
    grade_ = grade;
}