#include "lab06/entities/student.hpp"

#include <stdexcept>

Student::Student(int id, const std::string& name, const std::string& surname, int year)
    : id_(id), name_(name), surname_(surname), year_(year) {
    validate_id(id);
    validate_name(name);
    validate_name(surname);
    validate_year(year);
}

void Student::validate_id(int id) {
    if (id <= 0) {
        throw std::invalid_argument("Student ID must be positive");
    }
}

void Student::validate_name(const std::string& name) {
    if (name.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Name must not be empty or whitespace");
    }
}

void Student::validate_year(int year) {
    if (year < 1 || year > 6) {
        throw std::invalid_argument("Student year must be between 1 and 6");
    }
}
void Student::set_name(const std::string& name) {
    validate_name(name);
    name_ = name;
}

void Student::set_surname(const std::string& surname) {
    validate_name(surname);
    surname_ = surname;
}

void Student::set_year(int year) {
    validate_year(year);
    year_ = year;
}

void Student::promote_to_next_year() {
    set_year(year_ + 1);
}