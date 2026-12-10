#pragma once

#include <cstddef>
#include <memory>
#include <string>

#include "repositories/university_repository.hpp"
class StudentCriterion;
class UniversityCommandService {
   private:
    UniversityRepository& repository_;

   public:
    explicit UniversityCommandService(UniversityRepository& repository) : repository_(repository) {
    }

    // Students
    bool add_student(std::unique_ptr<Student> student);

    bool update_student(int id, const std::string& name, const std::string& surname, int year);

    bool promote_student(int id);
    bool remove_student(int id);

    // Courses
    bool add_course(int id, const std::string& name, int hours);

    bool update_course(int id, const std::string& name, int hours);

    bool remove_course(int id);

    // Enrollments
    bool add_enrollment(int student_id, int course_id);

    bool set_grade(int student_id, int course_id, Grade grade);

    bool remove_enrollment(int student_id, int course_id);
    std::size_t remove_students(const StudentCriterion& criterion);
};