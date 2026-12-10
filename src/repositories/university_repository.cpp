#include "lab06/repositories/university_repository.hpp"

// Students

bool UniversityRepository::add_student(std::unique_ptr<Student> student) {
    if (!student) {
        return false;
    }

    const int id = student->id();

    return students_.try_emplace(id, std::move(student)).second;
}

Student* UniversityRepository::find_student(int id) {
    auto it = students_.find(id);

    return it != students_.end() ? it->second.get() : nullptr;
}

const Student* UniversityRepository::find_student(int id) const {
    auto it = students_.find(id);

    return it != students_.end() ? it->second.get() : nullptr;
}

bool UniversityRepository::remove_student(int id) {
    return students_.erase(id) != 0;
}

std::vector<const Student*> UniversityRepository::students() const {
    std::vector<const Student*> result;
    result.reserve(students_.size());

    for (const auto& entry : students_) {
        result.push_back(entry.second.get());
    }

    return result;
}

// Courses

bool UniversityRepository::add_course(int id, const std::string& name, int hours) {
    return courses_.try_emplace(id, id, name, hours).second;
}

Course* UniversityRepository::find_course(int id) {
    auto it = courses_.find(id);

    return it != courses_.end() ? &it->second : nullptr;
}

const Course* UniversityRepository::find_course(int id) const {
    auto it = courses_.find(id);

    return it != courses_.end() ? &it->second : nullptr;
}

bool UniversityRepository::remove_course(int id) {
    return courses_.erase(id) != 0;
}

std::vector<const Course*> UniversityRepository::courses() const {
    std::vector<const Course*> result;
    result.reserve(courses_.size());

    for (const auto& entry : courses_) {
        result.push_back(&entry.second);
    }

    return result;
}

// Enrollments

bool UniversityRepository::add_enrollment(int student_id, int course_id, Grade grade) {
    return enrollments_
        .try_emplace(std::make_pair(student_id, course_id), student_id, course_id, grade)
        .second;
}

Enrollment* UniversityRepository::find_enrollment(int student_id, int course_id) {
    auto it = enrollments_.find({student_id, course_id});

    return it != enrollments_.end() ? &it->second : nullptr;
}

const Enrollment* UniversityRepository::find_enrollment(int student_id, int course_id) const {
    auto it = enrollments_.find({student_id, course_id});

    return it != enrollments_.end() ? &it->second : nullptr;
}

bool UniversityRepository::remove_enrollment(int student_id, int course_id) {
    return enrollments_.erase({student_id, course_id}) != 0;
}

std::vector<const Enrollment*> UniversityRepository::enrollments() const {
    std::vector<const Enrollment*> result;
    result.reserve(enrollments_.size());

    for (const auto& entry : enrollments_) {
        result.push_back(&entry.second);
    }

    return result;
}