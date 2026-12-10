#include "ui/console_menu.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <limits>
#include <stdexcept>

#include "ui/input.hpp"

ConsoleMenu::ConsoleMenu(UniversityCommandService& command, const UniversityQueryService& query,
                         const StudentRegistry& student_registry,
                         const CriterionRegistry& criterion_registry)
    : command_(command),
      query_(query),
      student_registry_(student_registry),
      criterion_registry_(criterion_registry) {
}

void ConsoleMenu::print_menu() const {
    std::cout << "\n=== University ===\n"
              << "1. Add student\n"
              << "2. Update student\n"
              << "3. Remove student\n"
              << "4. Show students\n"
              << "5. Add course\n"
              << "6. Update course\n"
              << "7. Remove course\n"
              << "8. Show courses\n"
              << "9. Add enrollment\n"
              << "10. Set grade\n"
              << "11. Remove enrollment\n"
              << "12. Show enrollments\n"
              << "13. Find students\n"
              << "14. Count students\n"
              << "15. Remove students by criterion\n"
              << "16. Top students\n"
              << "0. Exit\n";
}

void ConsoleMenu::run() {
    while (true) {
        print_menu();

        try {
            int choice = read<int>("Choice: ");

            switch (choice) {
                case 0:
                    return;
                case 1:
                    add_student();
                    break;
                case 2:
                    update_student();
                    break;
                case 3:
                    remove_student();
                    break;
                case 4:
                    show_students();
                    break;
                case 5:
                    add_course();
                    break;
                case 6:
                    update_course();
                    break;
                case 7:
                    remove_course();
                    break;
                case 8:
                    show_courses();
                    break;
                case 9:
                    add_enrollment();
                    break;
                case 10:
                    set_grade();
                    break;
                case 11:
                    remove_enrollment();
                    break;
                case 12:
                    show_enrollments();
                    break;
                case 13:
                    find_students();
                    break;
                case 14:
                    count_students();
                    break;
                case 15:
                    remove_students();
                    break;
                case 16:
                    show_top_students();
                    break;

                default:
                    std::cout << "Unknown command\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';

            if (std::cin.eof()) {
                return;
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void ConsoleMenu::add_student() {
    int index = 1;

    for (const auto& entry : student_registry_) {
        std::cout << index++ << ". " << entry.first << '\n';
    }

    int choice = read<int>("Student type: ");

    if (choice < 1 || static_cast<std::size_t>(choice) > student_registry_.size()) {
        throw std::invalid_argument("Unknown student type");
    }

    auto it = student_registry_.begin();

    std::advance(it, choice - 1);

    auto student = it->second();

    std::cout << (command_.add_student(std::move(student)) ? "Student added\n"
                                                           : "Student already exists\n");
}
void ConsoleMenu::update_student() {
    int id = read<int>("ID: ");
    auto name = read<std::string>("Name: ");
    auto surname = read<std::string>("Surname: ");
    int year = read<int>("Year: ");

    std::cout << (command_.update_student(id, name, surname, year) ? "Student updated\n"
                                                                   : "Student not found\n");
}

void ConsoleMenu::remove_student() {
    int id = read<int>("ID: ");

    std::cout << (command_.remove_student(id) ? "Student removed\n" : "Student not found\n");
}

void ConsoleMenu::print_student(const Student& student) const {
    std::cout << student.id() << " | " << student.name() << " " << student.surname()
              << " | Year: " << student.year() << " | Tuition: " << student.tuition_fee();

    auto average = query_.average_grade(student.id());

    if (average) {
        std::cout << " | Average: " << *average;
    } else {
        std::cout << " | No grades";
    }

    std::cout << '\n';
}

void ConsoleMenu::show_students() const {
    const auto students = query_.students();

    std::for_each(students.begin(), students.end(),
                  [this](const Student* student) { print_student(*student); });
}

void ConsoleMenu::add_course() {
    int id = read<int>("ID: ");
    auto name = read<std::string>("Name: ");
    int hours = read<int>("Hours: ");

    std::cout << (command_.add_course(id, name, hours) ? "Course added\n"
                                                       : "Course already exists\n");
}

void ConsoleMenu::update_course() {
    int id = read<int>("ID: ");
    auto name = read<std::string>("Name: ");
    int hours = read<int>("Hours: ");

    std::cout << (command_.update_course(id, name, hours) ? "Course updated\n"
                                                          : "Course not found\n");
}

void ConsoleMenu::remove_course() {
    int id = read<int>("ID: ");

    std::cout << (command_.remove_course(id) ? "Course removed\n" : "Course not found\n");
}

void ConsoleMenu::show_courses() const {
    const auto courses = query_.courses();

    std::for_each(courses.begin(), courses.end(), [](const Course* course) {
        std::cout << course->id() << " | " << course->name() << " | " << course->hours()
                  << " hours\n";
    });
}

void ConsoleMenu::add_enrollment() {
    int student_id = read<int>("Student ID: ");
    int course_id = read<int>("Course ID: ");

    std::cout << (command_.add_enrollment(student_id, course_id) ? "Enrollment added\n"
                                                                 : "Cannot add enrollment\n");
}

void ConsoleMenu::set_grade() {
    int student_id = read<int>("Student ID: ");
    int course_id = read<int>("Course ID: ");
    int grade = read<int>("Grade (0, 2-5): ");

    std::cout << (command_.set_grade(student_id, course_id, static_cast<Grade>(grade))
                      ? "Grade updated\n"
                      : "Enrollment not found\n");
}

void ConsoleMenu::remove_enrollment() {
    int student_id = read<int>("Student ID: ");
    int course_id = read<int>("Course ID: ");

    std::cout << (command_.remove_enrollment(student_id, course_id) ? "Enrollment removed\n"
                                                                    : "Enrollment not found\n");
}

void ConsoleMenu::show_enrollments() const {
    const auto enrollments = query_.enrollments();

    std::for_each(enrollments.begin(), enrollments.end(), [](const Enrollment* enrollment) {
        std::cout << "Student: " << enrollment->student_id()
                  << " | Course: " << enrollment->course_id()
                  << " | Grade: " << static_cast<int>(enrollment->grade()) << '\n';
    });
}

std::unique_ptr<StudentCriterion> ConsoleMenu::select_criterion() const {
    int index = 1;

    for (const auto& entry : criterion_registry_) {
        std::cout << index++ << ". " << entry.first << '\n';
    }

    int choice = read<int>("Criterion: ");

    if (choice < 1 || static_cast<std::size_t>(choice) > criterion_registry_.size()) {
        throw std::invalid_argument("Unknown criterion");
    }

    auto it = criterion_registry_.begin();

    std::advance(it, choice - 1);

    return it->second();
}

void ConsoleMenu::find_students() const {
    auto criterion = select_criterion();

    const auto students = query_.find_students(*criterion);

    for (const Student* student : students) {
        print_student(*student);
    }
}

void ConsoleMenu::count_students() const {
    auto criterion = select_criterion();

    std::cout << "Count: " << query_.count_students(*criterion) << '\n';
}

void ConsoleMenu::remove_students() {
    auto criterion = select_criterion();

    std::cout << "Removed: " << command_.remove_students(*criterion) << '\n';
}

void ConsoleMenu::show_top_students() const {
    int n = read<int>("N: ");

    if (n <= 0) {
        throw std::invalid_argument("N must be positive");
    }

    const auto students = query_.top_students(static_cast<std::size_t>(n));

    for (const Student* student : students) {
        print_student(*student);
    }
}