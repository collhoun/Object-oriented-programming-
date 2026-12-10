#pragma once

#include "factories/registry.hpp"
#include "services/university_command_service.hpp"
#include "services/university_query_service.hpp"

class ConsoleMenu {
   private:
    UniversityCommandService& command_;
    const UniversityQueryService& query_;

    const StudentRegistry& student_registry_;
    const CriterionRegistry& criterion_registry_;

    void print_menu() const;

    void add_student();
    void update_student();
    void remove_student();
    void show_students() const;

    void add_course();
    void update_course();
    void remove_course();
    void show_courses() const;

    void add_enrollment();
    void set_grade();
    void remove_enrollment();
    void show_enrollments() const;

    void find_students() const;
    void count_students() const;
    void remove_students();
    void show_top_students() const;

    std::unique_ptr<StudentCriterion> select_criterion() const;

    void print_student(const Student& student) const;

   public:
    ConsoleMenu(UniversityCommandService& command, const UniversityQueryService& query,
                const StudentRegistry& student_registry,
                const CriterionRegistry& criterion_registry);

    void run();
};