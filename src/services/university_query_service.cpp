#include "services/university_query_service.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>

#include "criteria/student_criterion.hpp"

const Student* UniversityQueryService::find_student(int id) const {
    return repository_.find_student(id);
}

const Course* UniversityQueryService::find_course(int id) const {
    return repository_.find_course(id);
}

const Enrollment* UniversityQueryService::find_enrollment(int student_id, int course_id) const {
    return repository_.find_enrollment(student_id, course_id);
}

std::vector<const Student*> UniversityQueryService::students() const {
    return repository_.students();
}

std::vector<const Course*> UniversityQueryService::courses() const {
    return repository_.courses();
}

std::vector<const Enrollment*> UniversityQueryService::enrollments() const {
    return repository_.enrollments();
}

std::optional<double> UniversityQueryService::average_grade(int student_id) const {
    const auto enrollments = repository_.enrollments();

    const auto predicate = [student_id](const Enrollment* e) {
        return e->student_id() == student_id && e->grade() != Grade::NotGraded;
    };

    const auto count = std::count_if(enrollments.begin(), enrollments.end(), predicate);

    if (count == 0) {
        return std::nullopt;
    }

    const double sum = std::accumulate(
        enrollments.begin(), enrollments.end(), 0.0, [&predicate](double sum, const Enrollment* e) {
            return sum + (predicate(e) ? static_cast<int>(e->grade()) : 0);
        });

    return sum / count;
}

std::vector<const Student*> UniversityQueryService::top_students(std::size_t n) const {
    auto students = repository_.students();

    std::sort(students.begin(), students.end(), [this](const Student* a, const Student* b) {
        return average_grade(a->id()).value_or(0.0) > average_grade(b->id()).value_or(0.0);
    });

    if (students.size() > n) {
        students.resize(n);
    }

    return students;
}

std::vector<const Student*> UniversityQueryService::find_students(
    const StudentCriterion& criterion) const {
    const auto students = repository_.students();

    std::vector<const Student*> result;

    std::copy_if(
        students.begin(), students.end(), std::back_inserter(result),
        [this, &criterion](const Student* student) { return criterion.matches(*student, *this); });

    return result;
}

std::size_t UniversityQueryService::count_students(const StudentCriterion& criterion) const {
    const auto students = repository_.students();

    return std::count_if(
        students.begin(), students.end(),
        [this, &criterion](const Student* student) { return criterion.matches(*student, *this); });
}