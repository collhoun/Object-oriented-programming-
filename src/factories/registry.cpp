#include "factories/registry.hpp"

#include <iostream>

#include "lab06/criteria/average_grade_criterion.hpp"
#include "lab06/criteria/course_criterion.hpp"
#include "lab06/entities/budget_student.hpp"
#include "lab06/entities/contract_student.hpp"

namespace {

std::unique_ptr<Student> create_budget_student() {
    int id, year;
    std::string name, surname;

    std::cout << "ID: ";
    std::cin >> id;

    std::cout << "Name: ";
    std::cin >> name;

    std::cout << "Surname: ";
    std::cin >> surname;

    std::cout << "Year: ";
    std::cin >> year;

    return std::make_unique<BudgetStudent>(id, name, surname, year);
}

std::unique_ptr<Student> create_contract_student() {
    int id, year, tuition_fee, contract_end_year;
    std::string name, surname;

    std::cout << "ID: ";
    std::cin >> id;

    std::cout << "Name: ";
    std::cin >> name;

    std::cout << "Surname: ";
    std::cin >> surname;

    std::cout << "Year: ";
    std::cin >> year;

    std::cout << "Tuition fee: ";
    std::cin >> tuition_fee;

    std::cout << "Contract end year: ";
    std::cin >> contract_end_year;

    return std::make_unique<ContractStudent>(id, name, surname, year, tuition_fee,
                                             contract_end_year);
}

std::unique_ptr<StudentCriterion> create_average_criterion() {
    double min_grade;

    std::cout << "Minimum average grade: ";
    std::cin >> min_grade;

    return std::make_unique<AverageGradeCriterion>(min_grade);
}

std::unique_ptr<StudentCriterion> create_course_criterion() {
    int course_id;

    std::cout << "Course ID: ";
    std::cin >> course_id;

    return std::make_unique<CourseCriterion>(course_id);
}

}  // namespace

StudentRegistry create_student_registry() {
    return {{"Budget student", create_budget_student},
            {"Contract student", create_contract_student}};
}

CriterionRegistry create_criterion_registry() {
    return {{"Average grade", create_average_criterion}, {"Course", create_course_criterion}};
}