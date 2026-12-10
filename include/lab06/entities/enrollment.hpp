#pragma once

#include "grade.hpp"

class Enrollment {
   private:
    int student_id_;
    int course_id_;
    Grade grade_;

    static void validate_id(int id);
    static void validate_grade(Grade grade);

   public:
    Enrollment(int student_id, int course_id, Grade grade = Grade::NotGraded);

    Enrollment(const Enrollment&) = delete;
    Enrollment& operator=(const Enrollment&) = delete;

    Enrollment(Enrollment&&) = delete;
    Enrollment& operator=(Enrollment&&) = delete;

    int student_id() const noexcept {
        return student_id_;
    }

    int course_id() const noexcept {
        return course_id_;
    }

    Grade grade() const noexcept {
        return grade_;
    }

    void set_grade(Grade grade);
};