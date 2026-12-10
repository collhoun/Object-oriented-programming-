#pragma once

#include <map>
#include <memory>
#include <utility>
#include <vector>

#include "lab06/entities/course.hpp"
#include "lab06/entities/enrollment.hpp"
#include "lab06/entities/student.hpp"

class UniversityRepository {
   private:
    std::map<int, std::unique_ptr<Student>> students_;
    std::map<int, Course> courses_;
    std::map<std::pair<int, int>, Enrollment> enrollments_;

   public:
    // Students
    bool add_student(std::unique_ptr<Student> student);

    Student* find_student(int id);
    const Student* find_student(int id) const;

    bool remove_student(int id);

    std::vector<const Student*> students() const;

    // Courses
    bool add_course(int id, const std::string& name, int hours);

    Course* find_course(int id);
    const Course* find_course(int id) const;

    bool remove_course(int id);

    std::vector<const Course*> courses() const;

    // Enrollments
    bool add_enrollment(int student_id, int course_id, Grade grade = Grade::NotGraded);

    Enrollment* find_enrollment(int student_id, int course_id);

    const Enrollment* find_enrollment(int student_id, int course_id) const;

    bool remove_enrollment(int student_id, int course_id);

    std::vector<const Enrollment*> enrollments() const;
};