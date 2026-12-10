#include "lab06/services/university_command_service.hpp"

#include <utility>

#include "criteria/student_criterion.hpp"
#include "services/university_query_service.hpp"

// Students

bool UniversityCommandService::add_student(std::unique_ptr<Student> student) {
    return repository_.add_student(std::move(student));
}

bool UniversityCommandService::update_student(int id, const std::string& name,
                                              const std::string& surname, int year) {
    Student* student = repository_.find_student(id);

    if (!student) {
        return false;
    }

    student->set_name(name);
    student->set_surname(surname);
    student->set_year(year);

    return true;
}

bool UniversityCommandService::promote_student(int id) {
    Student* student = repository_.find_student(id);

    if (!student) {
        return false;
    }

    student->promote_to_next_year();

    return true;
}

bool UniversityCommandService::remove_student(int id) {
    if (!repository_.find_student(id)) {
        return false;
    }

    for (const Enrollment* enrollment : repository_.enrollments()) {
        if (enrollment->student_id() == id) {
            repository_.remove_enrollment(enrollment->student_id(), enrollment->course_id());
        }
    }

    return repository_.remove_student(id);
}

// Courses

bool UniversityCommandService::add_course(int id, const std::string& name, int hours) {
    return repository_.add_course(id, name, hours);
}

bool UniversityCommandService::update_course(int id, const std::string& name, int hours) {
    Course* course = repository_.find_course(id);

    if (!course) {
        return false;
    }

    course->set_name(name);
    course->set_hours(hours);

    return true;
}

bool UniversityCommandService::remove_course(int id) {
    if (!repository_.find_course(id)) {
        return false;
    }

    for (const Enrollment* enrollment : repository_.enrollments()) {
        if (enrollment->course_id() == id) {
            repository_.remove_enrollment(enrollment->student_id(), enrollment->course_id());
        }
    }

    return repository_.remove_course(id);
}

// Enrollments

bool UniversityCommandService::add_enrollment(int student_id, int course_id) {
    if (!repository_.find_student(student_id)) {
        return false;
    }

    if (!repository_.find_course(course_id)) {
        return false;
    }

    return repository_.add_enrollment(student_id, course_id);
}

bool UniversityCommandService::set_grade(int student_id, int course_id, Grade grade) {
    Enrollment* enrollment = repository_.find_enrollment(student_id, course_id);

    if (!enrollment) {
        return false;
    }

    enrollment->set_grade(grade);

    return true;
}

bool UniversityCommandService::remove_enrollment(int student_id, int course_id) {
    return repository_.remove_enrollment(student_id, course_id);
}

std::size_t UniversityCommandService::remove_students(const StudentCriterion& criterion) {
    UniversityQueryService query(repository_);

    const auto students = query.find_students(criterion);

    std::size_t count = 0;

    for (const Student* student : students) {
        if (remove_student(student->id())) {
            ++count;
        }
    }

    return count;
}